#pragma once

#include <stddef.h>
#include <stdint.h>

#include "SpiLcdMaster.h"
#include "TestLog.h"
#include "capture/SpiCapture.h"

class VirtualLcd;

// DemoSender - animated demo sent over the self-test wiring like a real program with an LCD library.
// DemoSender - animowane demo wysylane przewodami autotestu jak prawdziwy program z biblioteka LCD.
// Demo przez SPI: nadajnik SPI (te same przewody co test petli) wysyla komendy
// wybranego sterownika jak prawdziwy program z biblioteka LCD:
//   1. rozrzucone kolorowe prostokaty,
//   2. ekran z napisami w roznych kolorach,
//   3. animacja zegara przez 5 sekund (sprite odswiezany w petli, jak w TFT_eSPI).
// Obraz ogladamy na stronie - to test emulatora na "zywym" programie.
class DemoSender {
public:
    // Binds the emulator and the log.
    // Podlacza emulator i log.
    DemoSender(VirtualLcd& lcd, TestLog& log) : lcd_(lcd), log_(log) {}

    // Sender and emulator pins.
    // Piny nadajnika i emulatora.
    void setPins(const LoopbackPins& pins, const SpiPins& capturePins) {
        pins_ = pins;
        capturePins_ = capturePins;
    }
    // Sender configured.
    // Nadajnik skonfigurowany.
    bool enabled() const { return pins_.sck >= 0; }

    // Queues the demo. false = unknown controller / test running.
    // Zleca demo. false = nieznany sterownik / trwa test.
    // driver: "ILI9341" albo "ST7789", resolution z listy sterownika (pusta = pierwsza), clockMhz: 10, 20 albo 40.
    bool start(const char* driver, const char* resolution, uint32_t clockMhz);
    // Runs a queued demo.
    // Wykonuje zlecone demo.
    void runPending();  // w petli rdzenia 0

private:

    // Whole demo: wires, init, three scenes.
    // Cale demo: przewody, init, trzy sceny.
    void run();

    // Scene 1: random rectangles.
    // Scena 1: losowe prostokaty.
    void rectangles(const LcdProfile& p);
    // Scene 2: coloured texts.
    // Scena 2: kolorowe napisy.
    void texts(const LcdProfile& p, uint32_t clockMhz);
    // Scene 3: 5 s sprite clock.
    // Scena 3: zegar ze sprite przez 5 s.
    void clock(const LcdProfile& p);

    // Sends text drawn with Font5x7.
    // Wysyla tekst rysowany fontem 5x7.
    // Grafika
    void drawText(uint16_t x, uint16_t y, const char* text, uint8_t size, uint16_t fg, uint16_t bg);
    // Text width in pixels.
    // Szerokosc tekstu w pikselach.
    uint16_t textWidth(const char* text, uint8_t size) const { return strlenSafe(text) * 6 * size; }
    // strlen accepting nullptr.
    // strlen akceptujacy nullptr.
    static size_t strlenSafe(const char* s);
    // Thick line in the sprite.
    // Gruba linia w sprite.
    void spriteLine(float x0, float y0, float x1, float y1, int thickness, uint16_t color);
    // Filled circle in the sprite.
    // Pelne kolo w sprite.
    void spriteDot(int cx, int cy, int r, uint16_t color);
    // Draws the clock face into the sprite.
    // Rysuje tarcze zegara w sprite.
    void renderClockFace(float hours, float minutes, float seconds);
    // Simple pseudo-random generator.
    // Prosty generator pseudolosowy.
    uint32_t random();

    // Emulator.
    // Emulator.
    VirtualLcd& lcd_;
    // Log.
    // Log.
    TestLog& log_;
    // Sender pins.
    // Piny nadajnika.
    LoopbackPins pins_ = {-1, -1, -1, -1, -1};
    // Emulator pins.
    // Piny emulatora.
    SpiPins capturePins_ = {-1, -1, -1, -1, -1};
    // Requested controller.
    // Zlecony sterownik.
    char driver_[16] = {};
    // Requested resolution.
    // Zlecona rozdzielczosc.
    char res_[16] = {};
    // Visible panel size.
    // Widoczny rozmiar panelu.
    uint16_t W_ = 240, H_ = 320;      // widoczne okno panelu (rysowanie wzgledem niego)
    // Clock sprite size.
    // Rozmiar sprite zegara.
    uint16_t clockSize_ = 180;         // zegar (kwadrat), dopasowany do panelu
    // SPI clock.
    // Zegar SPI.
    uint32_t clockMhz_ = 20;
    // Demo queued.
    // Demo zlecone.
    volatile bool pending_ = false;
    // SPI sender.
    // Nadajnik SPI.
    SpiLcdMaster master_;
    // Size of one sprite band in bytes (the clock is sent in bands).
    // Rozmiar jednego pasa sprite w bajtach (zegar wysylany pasami).
    static constexpr size_t kBandBytes = 16384;
    // Current band: first row and height in rows.
    // Biezacy pas: pierwszy wiersz i wysokosc w wierszach.
    uint16_t bandY_ = 0, bandH_ = 1;
    // One band of the clock sprite (clockSize_ x bandH_ pixels).
    // Jeden pas sprite zegara (clockSize_ x bandH_ pikseli).
    uint16_t* sprite_ = nullptr;
    // One character buffer.
    // Bufor jednego znaku.
    uint16_t glyph_[6 * 4 * 8 * 4];  // znak w rozmiarze do 4
    // Generator state.
    // Stan generatora.
    uint32_t seed_ = 1;
};
