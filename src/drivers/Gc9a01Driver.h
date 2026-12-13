#pragma once

#include "MipiDcsDriver.h"

// Gc9a01Driver - GC9A01 round 240x240 IPS, BGR, mirror X; 0xB6 like ILI9341.
// Gc9a01Driver - GC9A01 okragly 240x240 IPS, BGR, lustro X; 0xB6 jak ILI9341.
// GC9A01 (GC9A01A) - okragly panel IPS 240x240. Jak ILI9341: panel BGR w lustrze X
// (Adafruit_GC9A01A w rotacji 0 wysyla MADCTL = MX | BGR), a jak ST7789: kolory odwrocone, biblioteki wysylaja INVON.
// Komendy producenta (0xFE/0xEF odblokowanie rejestrow, gamma, napiecia) sa pomijane.
class Gc9a01Driver : public MipiDcsDriver {
public:
    // Name used in the console, settings and test profiles.
    // Nazwa w konsoli, ustawieniach i profilach testow.
    // Nazwa sterownika - takze na stronie, w ustawieniach i w profilach testow (test/SpiLcdMaster.cpp).
    static constexpr const char* kName = "GC9A01";

    // Panel sizes: {name, width, height, x, y, ...}; first = default.
    // Rozmiary paneli: {nazwa, szer, wys, x, y, ...}; pierwszy = domyslny.
    // Rozdzielczosci paneli z tym sterownikiem (pierwsza = domyslna).
    static constexpr PanelSize kPanels[] = {
        {"240x240", 240, 240, 0, 0, true},
    };

    // Panel traits: {memory width, height, BGR, mirror X, IPS[, mirror Y]}.
    // Cechy panelu: {szer. pamieci, wys., BGR, lustro X, IPS[, lustro Y]}.
    Gc9a01Driver() : MipiDcsDriver({240, 240, true, true, true}) {}

    // Controller name.
    // Nazwa sterownika.
    const char* name() const override { return kName; }

protected:
    // 0xB6 second parameter: SS/GS bits -> scan mirror.
    // 0xB6, drugi parametr: bity SS/GS -> lustro skanowania.
    // 0xB6 Display Function Control, drugi parametr: SS (bit 5) i GS (bit 6) - jak w ILI9341.
    void onParam(uint8_t cmd, uint8_t index, uint8_t value) override {
        MipiDcsDriver::onParam(cmd, index, value);
        if (cmd == 0xB6 && index == 1) setScanMirror(value & 0x20, value & 0x40);
    }

public:
    // Minimal start sequence + test image.
    // Minimalna sekwencja startowa + obraz testowy.
    void testInit(const PanelSize& panel) override {
        static const uint8_t madctl = MADCTL_MX | MADCTL_BGR;
        static const uint8_t colmod = 0x55;
        send(CMD_SWRESET);
        send(CMD_SLPOUT);
        send(CMD_MADCTL, &madctl, 1);
        send(CMD_COLMOD, &colmod, 1);
        send(CMD_INVON);
        send(CMD_DISPON);
        testPattern(panel);
    }
};
