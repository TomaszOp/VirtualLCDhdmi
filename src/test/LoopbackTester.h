#pragma once

#include <stddef.h>
#include <stdint.h>

#include "SpiLcdMaster.h"
#include "drivers/LcdDriver.h"
#include "TestLog.h"
#include "capture/SpiCapture.h"

class VirtualLcd;

// LoopbackTester - loopback self-test: the board sends a known image over its own SPI master into its
// emulator inputs and compares the frame buffer pixel by pixel (also rotation, byte count, display state).
// LoopbackTester - test petli: plytka wysyla znany obraz przez wlasne SPI master na swoje wejscia
// emulatora i porownuje bufor piksel po pikselu (takze obrot, liczbe bajtow, stan ekranu).
// Test pętli zwrotnej: ten sam ESP32-S3 wysyla przez SPI2 (master) sekwencje
// jak typowa biblioteka LCD, a przechwytywanie odbiera ja na pinach emulatora.
// Po wyslaniu obraz w buforze jest porownywany piksel po pikselu z oczekiwanym.
class LoopbackTester {
public:
    // Binds the emulator and the log.
    // Podlacza emulator i log.
    LoopbackTester(VirtualLcd& lcd, TestLog& log) : lcd_(lcd), log_(log) {}

    // Sender pins and emulator pins (for the wire check).
    // Piny nadajnika i emulatora (do sprawdzania przewodow).
    void setPins(const LoopbackPins& pins, const SpiPins& capturePins) {
        pins_ = pins;
        capturePins_ = capturePins;
    }
    // Sender configured.
    // Nadajnik skonfigurowany.
    bool enabled() const { return pins_.sck >= 0; }

    // Queues a test: "DRV", "DRV/RES", "DRV@MHz" or "all". false = busy / disabled.
    // Zleca test: "STER", "STER/ROZDZ", "STER@MHz" albo "all". false = zajety / wylaczony.
    // Zleca test. driver: "ILI9341", "ST7789/135x240" albo "all" (kazdy sterownik z pierwsza rozdzielczoscia),
    // opcjonalnie "@10" = tylko 10 MHz.
    // Sam test wykonuje runPending() w petli rdzenia 0 (nie w obsludze strony).
    bool start(const char* driver);
    // Runs a queued test (core 0 loop).
    // Wykonuje zlecony test (petla rdzenia 0).
    void runPending();

    // Toggles each sender pin and checks the matching input.
    // Przelacza kazdy pin nadajnika i sprawdza odpowiednie wejscie.
    // Sprawdza kazdy przewod osobno (wspolne z DemoSender). Wynik trafia do logu.
    static bool checkWires(const LoopbackPins& pins, const SpiPins& capturePins, TestLog& log);

private:
    // Whole test: wires, then profiles and clocks.
    // Caly test: przewody, potem profile i zegary.
    void run();
    // One controller/panel at one clock; logs the result.
    // Jeden sterownik/panel przy jednym zegarze; wynik do logu.
    bool runProfile(const LcdProfile& p, const PanelSize& panel, uint32_t clockHz);
    // Compares the frame buffer with the expected pattern; returns bad pixels.
    // Porownuje bufor z oczekiwanym wzorem; zwraca bledne piksele.
    uint32_t verify(const PanelSize& panel, char* firstError, size_t errLen);

    // Expected colour of pixel (x, y).
    // Oczekiwany kolor piksela (x, y).
    static uint16_t patternColor(uint16_t x, uint16_t y);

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
    char driver_[24] = {};
    // Requested resolution.
    // Zlecona rozdzielczosc.
    char res_[16] = {};
    // Requested clock, 0 = 10/20/40 MHz.
    // Zlecony zegar, 0 = 10/20/40 MHz.
    uint32_t clockMhz_ = 0;
    // Test queued.
    // Test zlecony.
    volatile bool pending_ = false;
    // SPI sender.
    // Nadajnik SPI.
    SpiLcdMaster master_;
};
