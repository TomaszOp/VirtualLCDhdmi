// HdmiOutput.cpp - HDMI output: geometry, line callback, boot screen.
//
// HdmiOutput.cpp - wyjscie HDMI: geometria, funkcja linii, ekran startowy.

#include "HdmiOutput.h"

#include <Adafruit_dvhstx.h>
#include <hardware/structs/systick.h>

#include <ctype.h>
#include <string.h>

#include "VirtualLcd.h"
#include "test/Font5x7.h"

namespace {

// Geometry - precomputed mapping of the frame buffer to the output, read by the line interrupt.
// Geometry - przeliczone odwzorowanie bufora na wyjscie, czytane przez przerwanie linii.
// Geometria liczona na rdzeniu 0, czytana w przerwaniu. Dwie kopie + wskaznik: przerwanie nigdy nie widzi
// polowicznie zapisanej struktury.
struct Geometry {
    const uint16_t* origin;  // piksel (0,0) obrazu po obrocie, w FrameBuffer
    int32_t stepX;           // przesuniecie w buforze o 1 piksel obrazu w prawo
    int32_t stepY;           // ... w dol
    uint16_t imgW, imgH;     // obraz po obrocie (piksele zrodlowe)
    uint16_t offX, offY;     // lewy gorny rog obrazu na wyjsciu
    uint8_t scale;
    bool on;                 // false = tylko tlo (brak obrazu, ekran wylaczony, zmiana sterownika)
    uint16_t xorMask;        // 0xFFFF przy inwersji
    uint16_t border;
    uint32_t gen;            // numer przeliczenia - uniewaznia pamiec linii
};

// Library object.
// Obiekt biblioteki.
DVHSTXScanline* s_hdmi = nullptr;
// Emulator.
// Emulator.
VirtualLcd* s_lcd = nullptr;
// Two geometry copies: active and being prepared.
// Dwie kopie geometrii: aktywna i przygotowywana.
Geometry s_geo[2] = {};
// Copy used by the interrupt.
// Kopia uzywana przez przerwanie.
Geometry* volatile s_active = &s_geo[0];
// Output size.
// Rozmiar wyjscia.
uint16_t s_outW = 640, s_outH = 480;

// Requested rotation, scale, border.
// Zadany obrot, skala, ramka.
uint16_t s_rotation = 0;
uint8_t s_scale = 0;
uint16_t s_border = 0;
// Recompute requested.
// Zadane przeliczenie.
volatile bool s_settingsChanged = true;
// Last seen emulator state (change detection).
// Ostatnio widziany stan emulatora (wykrywanie zmian).
uint32_t s_lastSeq = ~0u;
bool s_lastOn = false, s_lastInv = false;

// Last drawn line (reused when scale >= 2).
// Ostatnio narysowana linia (powtarzana przy skali >= 2).
// Pamiec ostatniej linii: przy skali >= 2 kolejne linie wyjscia sa identyczne - wystarczy kopia.
uint16_t s_lineCache[720] __attribute__((aligned(4)));
int32_t s_cacheRow = -1;
// Geometry generation of the cached line / current generation.
// Generacja geometrii zapamietanej linii / biezaca generacja.
uint32_t s_cacheGen = 0;
uint32_t s_gen = 0;

// Longest line time in CPU cycles.
// Najdluzszy czas linii w taktach procesora.
volatile uint32_t s_maxLineCycles = 0;

// Ekran startowy: bitmapa 1 bit/piksel 320x120, kolor na kazdy wiersz bitmapy, na wyjsciu 2x.
constexpr uint32_t kSplashW = 320, kSplashH = 120;
uint32_t s_splash[kSplashH][kSplashW / 32];
uint16_t s_splashColor[kSplashH];
volatile bool s_waiting = false;

// Fills 32-bit words (2 pixels each).
// Wypelnia slowa 32-bit (po 2 piksele).
// Wszystko na slowach 32-bit (2 piksele): bufor linii biblioteki jest wyrownany, offX parzysty, szerokosc
// wyjscia parzysta. Kod w RAM - memcpy/memset z flasha w przerwaniu dawalyby losowe opoznienia (cache XIP).
inline void __not_in_flash_func(fill32)(uint32_t* d, uint32_t words, uint32_t c2) {
    while (words--) *d++ = c2;
}

// Copies 32-bit words.
// Kopiuje slowa 32-bit.
inline void __not_in_flash_func(copy32)(uint32_t* d, const uint32_t* s, uint32_t words) {
    while (words--) *d++ = *s++;
}

// Line callback (DMA interrupt, RAM): boot screen or border + scaled/rotated image row.
// Funkcja linii (przerwanie DMA, RAM): ekran startowy albo ramka + przeskalowany/obrocony wiersz obrazu.
void __not_in_flash_func(drawLine)(uint32_t, uint32_t line, uint32_t* dst) {
    uint32_t t0 = systick_hw->cvr;
    const Geometry& g = *s_active;
    const uint32_t outWords = s_outW / 2;
    const uint32_t border2 = g.border | ((uint32_t)g.border << 16);

    if (s_waiting) {
        // 640: bez marginesu, 720: 40 px z kazdej strony
        const uint32_t splashY = (s_outH - kSplashH * 2) / 2, marginWords = (outWords - kSplashW) / 2;
        if (line < splashY || line >= splashY + kSplashH * 2) {
            fill32(dst, outWords, 0);
        } else {
            const uint32_t r = (line - splashY) / 2;
            const uint32_t fg = s_splashColor[r];
            uint32_t* p = dst;
            fill32(p, marginWords, 0);
            p += marginWords;
            for (uint32_t w = 0; w < kSplashW / 32; w++) {
                uint32_t bits = s_splash[r][w];
                for (uint32_t b = 0; b < 32; b++, bits >>= 1) *p++ = (bits & 1) ? fg * 0x00010001u : 0;
            }
            fill32(p, marginWords, 0);
        }
        s_cacheRow = -1;
        return;
    }

    if (!g.on || s_lcd->frameBusy() || line < g.offY || line >= (uint32_t)g.offY + g.imgH * g.scale) {
        fill32(dst, outWords, border2);
        s_cacheRow = -1;
    } else {
        const int32_t row = (line - g.offY) / g.scale;
        if (g.scale > 1 && row == s_cacheRow && s_cacheGen == g.gen) {
            copy32(dst, (const uint32_t*)s_lineCache, outWords);
        } else {
            const uint32_t leftWords = g.offX / 2;
            fill32(dst, leftWords, border2);
            const uint16_t* src = g.origin + row * g.stepY;
            const int32_t sx = g.stepX;
            const uint32_t x = g.xorMask | ((uint32_t)g.xorMask << 16);
            const uint32_t n = g.imgW;
            uint32_t* p = dst + leftWords;
            switch (g.scale) {
                case 1: {
                    uint32_t i = 0;
                    for (; i + 1 < n; i += 2, src += 2 * sx) *p++ = (src[0] | ((uint32_t)src[sx] << 16)) ^ x;
                    if (i < n) *p++ = (src[0] | ((uint32_t)g.border << 16)) ^ (x & 0xFFFF);  // nieparzysta szerokosc
                    break;
                }
                case 2:
                    for (uint32_t i = 0; i < n; i++, src += sx) *p++ = (*src * 0x00010001u) ^ x;
                    break;
                default: {
                    uint16_t* q = (uint16_t*)p;
                    const uint16_t x16 = g.xorMask;
                    for (uint32_t i = 0; i < n; i++, src += sx) {
                        uint16_t c = *src ^ x16;
                        for (uint32_t k = 0; k < g.scale; k++) *q++ = c;
                    }
                    if ((uintptr_t)q & 2) *q++ = g.border;
                    p = (uint32_t*)q;
                    break;
                }
            }
            fill32(p, outWords - (p - dst), border2);
            if (g.scale > 1) {
                copy32((uint32_t*)s_lineCache, dst, outWords);
                s_cacheRow = row;
                s_cacheGen = g.gen;
            }
        }
    }

    // SysTick (uruchomiony przez arduino-pico, rvr 0xFFFFFF) liczy w dol, takt = zegar systemowy
    uint32_t dt = (t0 - systick_hw->cvr) & 0xFFFFFF;
    if (dt > s_maxLineCycles) s_maxLineCycles = dt;
}

// Computes geometry into the inactive copy and switches the pointer.
// Liczy geometrie w nieaktywnej kopii i przelacza wskaznik.
void recompute() {
    Geometry& g = (s_active == &s_geo[0]) ? s_geo[1] : s_geo[0];
    g = {};
    g.border = s_border;
    g.gen = ++s_gen;
    const PanelSize* p = s_lcd->currentPanel();
    const FrameBuffer& fb = s_lcd->frameBuffer();
    VirtualLcdStatus st = s_lcd->status();
    if (p && fb.pixels() && fb.width() && st.displayOn) {
        const int32_t stride = fb.width();
        const uint16_t w = p->width, h = p->height;
        const uint16_t* base = fb.pixels() + p->y * stride + p->x;  // lewy gorny rog okna panelu
        switch (s_rotation) {
            case 90:  // obrot w prawo: obraz W=h, H=w
                g.origin = base + (h - 1) * stride;
                g.stepX = -stride;
                g.stepY = 1;
                g.imgW = h;
                g.imgH = w;
                break;
            case 180:
                g.origin = base + (h - 1) * stride + (w - 1);
                g.stepX = -1;
                g.stepY = -stride;
                g.imgW = w;
                g.imgH = h;
                break;
            case 270:
                g.origin = base + (w - 1);
                g.stepX = stride;
                g.stepY = -1;
                g.imgW = h;
                g.imgH = w;
                break;
            default:
                g.origin = base;
                g.stepX = 1;
                g.stepY = stride;
                g.imgW = w;
                g.imgH = h;
                break;
        }
        uint8_t fit = 1;
        while ((fit + 1) * g.imgW <= s_outW && (fit + 1) * g.imgH <= s_outH && fit < 4) fit++;
        g.scale = (s_scale == 0 || s_scale > fit) ? fit : s_scale;
        if (g.imgW * g.scale <= s_outW && g.imgH * g.scale <= s_outH) {
            g.offX = ((s_outW - g.imgW * g.scale) / 2) & ~1u;  // parzysty: zapis slowami 32-bit
            g.offY = (s_outH - g.imgH * g.scale) / 2;
            g.xorMask = st.inverted ? 0xFFFF : 0;
            g.on = true;
        }
    }
    __dmb();
    s_active = &g;
}

}  // namespace

bool HdmiOutput::create(uint16_t width) {
    if (s_hdmi) return true;
    DVHSTXResolution res = width == 720 ? DVHSTX_RESOLUTION_360x240 : DVHSTX_RESOLUTION_320x240;
    s_hdmi = new DVHSTXScanline(DVHSTX_PINOUT_DEFAULT, res);
    return s_hdmi != nullptr;
}

bool HdmiOutput::begin(VirtualLcd& lcd) {
    if (!s_hdmi) return false;
    s_lcd = &lcd;
    recompute();
    if (!s_hdmi->begin(drawLine)) return false;
    s_outW = s_hdmi->width();
    s_outH = s_hdmi->height();
    s_settingsChanged = true;
    poll();
    return true;
}

void HdmiOutput::setRotation(uint16_t degrees) {
    s_rotation = (degrees == 90 || degrees == 180 || degrees == 270) ? degrees : 0;
    s_settingsChanged = true;
}

void HdmiOutput::setScale(uint8_t scale) {
    s_scale = scale <= 4 ? scale : 0;
    s_settingsChanged = true;
}

void HdmiOutput::setBorder(uint16_t rgb565) {
    s_border = rgb565;
    s_settingsChanged = true;
}

void HdmiOutput::poll() {
    if (!s_lcd) return;
    VirtualLcdStatus st = s_lcd->status();
    if (s_waiting && st.capture.bytes > 0) s_waiting = false;  // pierwsze dane SPI - koniec ekranu startowego
    uint32_t seq = s_lcd->driverSeq();
    if (!s_settingsChanged && seq == s_lastSeq && st.displayOn == s_lastOn && st.inverted == s_lastInv) return;
    s_settingsChanged = false;
    s_lastSeq = seq;
    s_lastOn = st.displayOn;
    s_lastInv = st.inverted;
    recompute();
}

void HdmiOutput::splashClear() {
    memset(s_splash, 0, sizeof(s_splash));
    memset(s_splashColor, 0, sizeof(s_splashColor));
}

void HdmiOutput::splashText(uint8_t row, const char* text, uint16_t color, uint8_t size, bool center) {
    if (size < 1) size = 1;
    if (size > 2) size = 2;
    const uint32_t y0 = row * 10;
    if (y0 + 7 * size > kSplashH) return;
    const uint32_t textW = strlen(text) * 6 * size;
    uint32_t x = center && textW < kSplashW ? (kSplashW - textW) / 2 : 4;
    for (uint32_t y = y0; y < y0 + 8 * size && y < kSplashH; y++) s_splashColor[y] = color;
    for (; *text && x + 5 * size <= kSplashW; text++, x += 6 * size) {
        const char ch = toupper((unsigned char)*text);
        const uint8_t* cols = kFont5x7[0].cols;
        for (const auto& gl : kFont5x7)
            if (gl.ch == ch) cols = gl.cols;
        for (uint32_t cx = 0; cx < 5 * size; cx++)
            for (uint32_t cy = 0; cy < 7 * size; cy++)
                if (cols[cx / size] & (1 << (cy / size))) {
                    const uint32_t px = x + cx, py = y0 + cy;
                    s_splash[py][px / 32] |= 1u << (px % 32);
                }
    }
}

void HdmiOutput::setWaiting(bool waiting) { s_waiting = waiting; }

bool HdmiOutput::waiting() { return s_waiting; }

uint16_t HdmiOutput::width() { return s_outW; }
uint16_t HdmiOutput::height() { return s_outH; }
uint32_t HdmiOutput::frameCount() { return s_hdmi ? s_hdmi->getFrameCount() : 0; }
uint8_t HdmiOutput::activeScale() { return s_active->on ? s_active->scale : 0; }

uint32_t HdmiOutput::takeMaxLineUs() {
    uint32_t c = s_maxLineCycles;
    s_maxLineCycles = 0;
    return c / (rp2040.f_cpu() / 1000000);
}
