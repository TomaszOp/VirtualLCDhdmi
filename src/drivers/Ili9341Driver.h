#pragma once

#include "MipiDcsDriver.h"

// Ili9341Driver - ILI9341 240x320: BGR panel mirrored in X; handles 0xB6 scan direction.
// Ili9341Driver - ILI9341 240x320: panel BGR w lustrze X; obsluga 0xB6 (kierunek skanowania).
// ILI9341 240x320. Typowy modul ma panel BGR zamontowany w lustrze X
// (dlatego biblioteki w rotacji 0 ustawiaja MADCTL = MX | BGR).
class Ili9341Driver : public MipiDcsDriver {
public:
    // Name used in the console, settings and test profiles.
    // Nazwa w konsoli, ustawieniach i profilach testow.
    // Nazwa sterownika - takze na stronie, w ustawieniach i w profilach testow (test/SpiLcdMaster.cpp).
    static constexpr const char* kName = "ILI9341";

    // Panel sizes: {name, width, height, x, y, ...}; first = default.
    // Rozmiary paneli: {nazwa, szer, wys, x, y, ...}; pierwszy = domyslny.
    // Rozdzielczosci paneli z tym sterownikiem (pierwsza = domyslna).
    static constexpr PanelSize kPanels[] = {
        {"240x320", 240, 320, 0, 0},
    };

    // Panel traits: {memory width, height, BGR, mirror X, IPS[, mirror Y]}.
    // Cechy panelu: {szer. pamieci, wys., BGR, lustro X, IPS[, lustro Y]}.
    Ili9341Driver() : MipiDcsDriver({240, 320, true, true, false}) {}

    // Controller name.
    // Nazwa sterownika.
    const char* name() const override { return kName; }

protected:
    // 0xB6 second parameter: SS/GS bits -> scan mirror.
    // 0xB6, drugi parametr: bity SS/GS -> lustro skanowania.
    // 0xB6 Display Function Control, drugi parametr: SS (bit 5) odwraca kierunek zrodel (poziomo),
    // GS (bit 6) kierunek bramek (pionowo). Adafruit wysyla 0x82 (oba 0), LovyanGFX 0xC2 (GS = 1).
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
        send(CMD_DISPON);
        testPattern(panel);
    }
};
