#pragma once

#include "MipiDcsDriver.h"

// Ili9488Driver - ILI9488 320x480. Over SPI it accepts only 18-bit colour (COLMOD 0x66, 3 bytes per pixel,
// converted to RGB565 by MipiDcsDriver). Typical module: BGR panel mirrored in X (libraries send
// MADCTL = MX | BGR in rotation 0), like ILI9341. Frame buffer 320x480x2 = 300 KB of SRAM.
// Ili9488Driver - ILI9488 320x480. Po SPI przyjmuje tylko kolor 18 bit (COLMOD 0x66, 3 bajty na piksel,
// MipiDcsDriver zamienia je na RGB565). Typowy modul: panel BGR w lustrze X (biblioteki w rotacji 0
// wysylaja MADCTL = MX | BGR), jak ILI9341. Bufor obrazu 320x480x2 = 300 KB SRAM.
class Ili9488Driver : public MipiDcsDriver {
public:
    // Name used in the console, settings and test profiles.
    // Nazwa w konsoli, ustawieniach i profilach testow.
    static constexpr const char* kName = "ILI9488";

    // Panel sizes: {name, width, height, x, y}; first = default.
    // Rozmiary paneli: {nazwa, szer, wys, x, y}; pierwszy = domyslny.
    static constexpr PanelSize kPanels[] = {
        {"320x480", 320, 480, 0, 0},
    };

    // Panel traits: {memory width, height, BGR, mirror X, IPS}.
    // Cechy panelu: {szer. pamieci, wys., BGR, lustro X, IPS}.
    Ili9488Driver() : MipiDcsDriver({320, 480, true, true, false}) {}

    // Controller name.
    // Nazwa sterownika.
    const char* name() const override { return kName; }

protected:
    // 0xB6 Display Function Control, second parameter: SS (bit 5) and GS (bit 6) - as in ILI9341.
    // 0xB6 Display Function Control, drugi parametr: SS (bit 5) i GS (bit 6) - jak w ILI9341.
    void onParam(uint8_t cmd, uint8_t index, uint8_t value) override {
        MipiDcsDriver::onParam(cmd, index, value);
        if (cmd == 0xB6 && index == 1) setScanMirror(value & 0x20, value & 0x40);
    }

public:
    // Minimal start sequence (18-bit colour, like over SPI) + test image.
    // Minimalna sekwencja startowa (kolor 18 bit, jak po SPI) + obraz testowy.
    void testInit(const PanelSize& panel) override {
        static const uint8_t madctl = MADCTL_MX | MADCTL_BGR;
        static const uint8_t colmod = 0x66;
        send(CMD_SWRESET);
        send(CMD_SLPOUT);
        send(CMD_MADCTL, &madctl, 1);
        send(CMD_COLMOD, &colmod, 1);
        send(CMD_DISPON);
        testPattern(panel);
    }
};
