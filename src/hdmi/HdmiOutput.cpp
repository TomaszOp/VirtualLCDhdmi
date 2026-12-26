// HdmiOutput.cpp - HDMI output: geometry, line callback, boot screen.
//
// HdmiOutput.cpp - wyjscie HDMI: geometria, funkcja linii, ekran startowy.

#include "HdmiOutput.h"

#include <Arduino.h>
#include <Adafruit_dvhstx.h>
#include <hardware/structs/systick.h>

#include <ctype.h>
#include <string.h>

#include "Config.h"
#include "VirtualLcd.h"
#include "test/Font5x7.h"
#include "lang/Lang.h"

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
    // Non-integer horizontal factor (aspect correction and/or zoom 1.33): line drawn with the 16.16 step.
    // Niecalkowity wspolczynnik w poziomie (korekta proporcji i/lub powiekszenie 1,33): linia krokiem 16.16.
    bool xFrac;
    // Non-integer vertical factor (zoom 1.33): source row from the 16.16 step, not line / scale.
    // Niecalkowity wspolczynnik w pionie (powiekszenie 1,33): wiersz zrodla krokiem 16.16, nie linia / skala.
    bool yFrac;
    // Output lines repeat source rows (vertical factor > 1) - the line cache is used.
    // Linie wyjscia powtarzaja wiersze zrodla (wspolczynnik w pionie > 1) - uzywana pamiec linii.
    bool repeatRows;
    // Image size on the output in pixels (after scale, zoom 4/3 and aspect 3/4).
    // Rozmiar obrazu na wyjsciu w pikselach (po skali, powiekszeniu 4/3 i korekcie 3/4).
    uint16_t outImgW, outImgH;
    // Source pixels per output pixel, fixed point 16.16 (xFrac / yFrac only).
    // Piksele zrodlowe na piksel wyjscia, staloprzecinkowo 16.16 (tylko xFrac / yFrac).
    uint32_t xStep, yStep;
    // Zoom 1.33 actually applied (false when it does not fit).
    // Powiekszenie 1,33 faktycznie uzyte (false, gdy sie nie miesci).
    bool zoom;
    // Zoom 4/3 at scale 1 without aspect correction - fast 3 -> 4 pixel path.
    // Powiekszenie 4/3 w skali 1 bez korekty - szybka sciezka 3 -> 4 piksele.
    bool zoom43;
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
bool s_aspect = false;
// Zoom 1.33: image enlarged 4/3 in both axes.
// Powiekszenie 1,33: obraz powiekszony 4/3 w obu osiach.
bool s_zoom = false;
// Recompute requested.
// Zadane przeliczenie.
volatile bool s_settingsChanged = true;
// Last seen emulator state (change detection).
// Ostatnio widziany stan emulatora (wykrywanie zmian).
uint32_t s_lastSeq = ~0u;
bool s_lastOn = false, s_lastInv = false;

// Last drawn line (reused when output lines repeat a source row).
// Ostatnio narysowana linia (powtarzana, gdy linie wyjscia powtarzaja wiersz zrodla).
// Pamiec ostatniej linii: przy skali >= 2 kolejne linie wyjscia sa identyczne - wystarczy kopia.
uint16_t s_lineCache[720] __attribute__((aligned(4)));
int32_t s_cacheRow = -1;
// Geometry generation of the cached line / current generation.
// Generacja geometrii zapamietanej linii / biezaca generacja.
uint32_t s_cacheGen = 0;
uint32_t s_gen = 0;

// Zoom made a line too long (set in the interrupt, handled in poll()) / limit in CPU cycles (~27 us).
// Powiekszenie wydluzylo linie za bardzo (ustawiane w przerwaniu, obslugiwane w poll()) / limit w taktach (~27 us).
volatile bool s_zoomOverload = false;
uint32_t s_zoomLimitCycles = 27u * 240u;

// Longest line time in CPU cycles.
// Najdluzszy czas linii w taktach procesora.
volatile uint32_t s_maxLineCycles = 0;

// Ekran startowy: bitmapa 1 bit/piksel 320x140, kolor na kazdy wiersz bitmapy, na wyjsciu 2x.
constexpr uint32_t kSplashW = 320, kSplashH = 140;
uint32_t s_splash[kSplashH][kSplashW / 32];
uint16_t s_splashColor[kSplashH];
volatile bool s_waiting = false;
#if VLCD_BUTTONS
// Button menu on the screen (the same bitmap, stays also during SPI data).
// Menu na przyciskach na ekranie (ta sama bitmapa, zostaje takze przy danych SPI).
volatile bool s_menu = false;
#endif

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

#if VLCD_BUTTONS
    const bool showBitmap = s_waiting || s_menu;
#else
    const bool showBitmap = s_waiting;
#endif
    if (showBitmap) {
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

    if (!g.on || s_lcd->frameBusy() || line < g.offY || line >= (uint32_t)g.offY + g.outImgH) {
        fill32(dst, outWords, border2);
        s_cacheRow = -1;
    } else {
        const uint32_t ly = line - g.offY;
        const int32_t row = g.yFrac ? (int32_t)((ly * g.yStep + g.yStep / 2) >> 16) : (int32_t)(ly / g.scale);
        if (g.repeatRows && row == s_cacheRow && s_cacheGen == g.gen) {
            copy32(dst, (const uint32_t*)s_lineCache, outWords);
        } else {
            const uint32_t leftWords = g.offX / 2;
            fill32(dst, leftWords, border2);
            const uint16_t* src = g.origin + row * g.stepY;
            const int32_t sx = g.stepX;
            const uint32_t x = g.xorMask | ((uint32_t)g.xorMask << 16);
            const uint32_t n = g.imgW;
            uint32_t* p = dst + leftWords;
            if (g.zoom43) {
                // Zoom 4/3 at scale 1: every 3 source pixels a,b,c -> 4 output pixels a,b,b,c (nearest neighbour),
                // two 32-bit writes, pointer steps only - no per-pixel multiply, same reads as scale 1.
                // Powiekszenie 4/3 w skali 1: co 3 piksele zrodla a,b,c -> 4 piksele wyjscia a,b,b,c (najblizszy
                // sasiad), dwa zapisy 32-bit, tylko przesuwanie wskaznika - bez mnozenia na piksel, odczyty jak w skali 1.
                uint32_t i = 0;
                for (; i + 3 <= n; i += 3, src += 3 * sx) {
                    const uint32_t b = src[sx];
                    *p++ = (src[0] | (b << 16)) ^ x;
                    *p++ = (b | ((uint32_t)src[2 * sx] << 16)) ^ x;
                }
                if (n - i == 2)
                    *p++ = (src[0] | ((uint32_t)src[sx] << 16)) ^ x;
                else if (n - i == 1)
                    *p++ = (src[0] | ((uint32_t)g.border << 16)) ^ (x & 0xFFFF);
            } else if (g.xFrac) {
                // Nearest neighbour with a 16.16 step (aspect 3/4, zoom 4/3 or both).
                // Najblizszy sasiad z krokiem 16.16 (korekta 3/4, powiekszenie 4/3 albo oba).
                uint16_t* q = (uint16_t*)p;
                const uint16_t x16 = g.xorMask;
                const uint32_t m = g.outImgW, st = g.xStep;
                uint32_t acc = st / 2;  // probka ze srodka piksela / sample at pixel centre
                for (uint32_t i = 0; i < m; i++, acc += st) *q++ = src[(int32_t)(acc >> 16) * sx] ^ x16;
                if ((uintptr_t)q & 2) *q++ = g.border;
                p = (uint32_t*)q;
            } else switch (g.scale) {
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
            if (g.repeatRows) {
                copy32((uint32_t*)s_lineCache, dst, outWords);
                s_cacheRow = row;
                s_cacheGen = g.gen;
            }
        }
    }

    // SysTick (uruchomiony przez arduino-pico, rvr 0xFFFFFF) liczy w dol, takt = zegar systemowy
    uint32_t dt = (t0 - systick_hw->cvr) & 0xFFFFFF;
    if (dt > s_maxLineCycles) s_maxLineCycles = dt;
    // Fail-safe: a zoomed line that nearly fills the line period would break the HDMI signal - poll() turns zoom off.
    // Zabezpieczenie: linia z powiekszeniem bliska okresowi linii zerwalaby sygnal HDMI - poll() wylacza powiekszenie.
    if (g.zoom && dt > s_zoomLimitCycles) s_zoomOverload = true;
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
        // Factors as fractions: x = scale * (zoom ? 4/3) * (aspect ? 3/4), y = scale * (zoom ? 4/3).
        // Wspolczynniki jako ulamki: x = skala * (zoom ? 4/3) * (korekta ? 3/4), y = skala * (zoom ? 4/3).
        // Zoom that does not fit even at scale 1 (e.g. 320x480 upright) is skipped.
        // Powiekszenie, ktore nie miesci sie nawet w skali 1 (np. 320x480 pionowo), jest pomijane.
        const bool zoom = s_zoom && g.imgW * 4 / 3 * (s_aspect ? 3 : 4) / 4 <= s_outW && g.imgH * 4 / 3 <= s_outH;
        const uint32_t numX = (zoom ? 4 : 1) * (s_aspect ? 3 : 1), denX = (zoom ? 3 : 1) * (s_aspect ? 4 : 1);
        const uint32_t numY = zoom ? 4 : 1, denY = zoom ? 3 : 1;
        g.zoom = zoom;
        // Image size on the output for a given scale. / Rozmiar obrazu na wyjsciu dla danej skali.
        auto outWidth = [&](uint32_t s) -> uint32_t { return g.imgW * s * numX / denX; };
        auto outHeight = [&](uint32_t s) -> uint32_t { return g.imgH * s * numY / denY; };
        uint8_t fit = 1;
        while (outWidth(fit + 1) <= s_outW && outHeight(fit + 1) <= s_outH && fit < 4) fit++;
        g.scale = (s_scale == 0 || s_scale > fit) ? fit : s_scale;
        g.outImgW = outWidth(g.scale);
        g.outImgH = outHeight(g.scale);
        g.xFrac = numX != denX;
        g.yFrac = numY != denY;
        g.zoom43 = zoom && !s_aspect && g.scale == 1;
        // Line cache only for whole repeats (>= 2x vertically); at 4/3 only every 4th line repeats - copying costs more.
        // Pamiec linii tylko przy pelnych powtorzeniach (>= 2x w pionie); przy 4/3 powtarza sie co 4. linia - kopia kosztuje wiecej.
        g.repeatRows = g.outImgH >= 2 * g.imgH;
        g.xStep = g.outImgW ? ((uint32_t)g.imgW << 16) / g.outImgW : 0x10000;
        g.yStep = g.outImgH ? ((uint32_t)g.imgH << 16) / g.outImgH : 0x10000;
        if (g.outImgW <= s_outW && g.outImgH <= s_outH) {
            g.offX = ((s_outW - g.outImgW) / 2) & ~1u;  // parzysty: zapis slowami 32-bit
            g.offY = (s_outH - g.outImgH) / 2;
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
    s_zoomLimitCycles = 27u * (rp2040.f_cpu() / 1000000);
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

void HdmiOutput::setAspect(bool on) {
    s_aspect = on;
    s_settingsChanged = true;
}

void HdmiOutput::setZoom(bool on) {
    s_zoom = on;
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
    if (s_zoomOverload) {
        s_zoomOverload = false;
        if (s_zoom) {
            s_zoom = false;
            s_settingsChanged = true;
            Serial.println(TXT_HDMI_ZOOM_OFF);
        }
    }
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

void HdmiOutput::splashFill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    for (uint32_t py = y; py < (uint32_t)y + h && py < kSplashH; py++) {
        if (!s_splashColor[py]) s_splashColor[py] = color;
        for (uint32_t px = x; px < (uint32_t)x + w && px < kSplashW; px++) s_splash[py][px / 32] |= 1u << (px % 32);
    }
}

void HdmiOutput::splashTextInverse(uint8_t row, const char* text, uint16_t color, uint8_t size) {
    splashText(row, text, color, size);
    // Bar one pixel above the text to one pixel below it; 6 px on the right stay free for the scroll bar.
    // Pasek od piksela nad tekstem do piksela pod nim; 6 px z prawej zostaje na pasek przewijania.
    const uint32_t y0 = row * 10, top = y0 ? y0 - 1 : 0, bottom = y0 + 7 * (size > 1 ? 2 : 1);
    for (uint32_t y = top; y <= bottom && y < kSplashH; y++) {
        s_splashColor[y] = color;
        for (uint32_t w = 0; w < kSplashW / 32; w++)
            s_splash[y][w] ^= w == kSplashW / 32 - 1 ? 0x03FFFFFFu : 0xFFFFFFFFu;
    }
}

void HdmiOutput::setMenu(bool on) {
#if VLCD_BUTTONS
    s_menu = on;
#else
    (void)on;
#endif
}

void HdmiOutput::setWaiting(bool waiting) { s_waiting = waiting; }

bool HdmiOutput::waiting() { return s_waiting; }

uint16_t HdmiOutput::width() { return s_outW; }
uint16_t HdmiOutput::height() { return s_outH; }
uint32_t HdmiOutput::frameCount() { return s_hdmi ? s_hdmi->getFrameCount() : 0; }
uint8_t HdmiOutput::activeScale() { return s_active->on ? s_active->scale : 0; }
bool HdmiOutput::activeZoom() { return s_active->on && s_active->zoom && s_zoom; }

uint32_t HdmiOutput::takeMaxLineUs() {
    uint32_t c = s_maxLineCycles;
    s_maxLineCycles = 0;
    return c / (rp2040.f_cpu() / 1000000);
}
