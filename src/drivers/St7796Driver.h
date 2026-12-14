#pragma once

#include "MipiDcsDriver.h"

// St7796Driver - ST7796 / ST7796S 320x480 (typical 3.5" and 4" SPI modules). Over SPI it takes 16-bit colour
// (COLMOD 0x55, libraries such as TFT_eSPI) or 18-bit (COLMOD 0x66) - both handled by MipiDcsDriver.
// Typical module: BGR panel mirrored in X (TFT_eSPI sends MADCTL = MX | BGR in rotation 0), like ILI9488.
// Frame buffer 320x480x2 = 300 KB of SRAM (the same as ILI9488, so the memory reserve does not grow).
// St7796Driver - ST7796 / ST7796S 320x480 (typowe moduly SPI 3,5" i 4"). Po SPI przyjmuje kolor 16 bit
// (COLMOD 0x55, biblioteki jak TFT_eSPI) albo 18 bit (COLMOD 0x66) - oba obsluguje MipiDcsDriver.
// Typowy modul: panel BGR w lustrze X (TFT_eSPI w rotacji 0 wysyla MADCTL = MX | BGR), jak ILI9488.
// Bufor obrazu 320x480x2 = 300 KB SRAM (tyle co ILI9488, wiec rezerwa pamieci nie rosnie).
class St7796Driver : public MipiDcsDriver {
public:
    // Name used in the console, settings and test profiles.
    // Nazwa w konsoli, ustawieniach i profilach testow.
    static constexpr const char* kName = "ST7796";

    // Panel sizes: {name, width, height, x, y}; first = default.
    // Rozmiary paneli: {nazwa, szer, wys, x, y}; pierwszy = domyslny.
    static constexpr PanelSize kPanels[] = {
        {"320x480", 320, 480, 0, 0},
    };

    // Panel traits: {memory width, height, BGR, mirror X, IPS}.
    // Cechy panelu: {szer. pamieci, wys., BGR, lustro X, IPS}.
    St7796Driver() : MipiDcsDriver({320, 480, true, true, false}) {}

    // Controller name.
    // Nazwa sterownika.
    const char* name() const override { return kName; }

protected:
    // 0xB6 Display Function Control, second parameter: SS (bit 5) and GS (bit 6) - as in ILI9341/ILI9488.
    // Vendor commands (0xF0 unlock, 0xE8, gamma ...) only change the analog panel setup - ignored.
    // 0xB6 Display Function Control, drugi parametr: SS (bit 5) i GS (bit 6) - jak w ILI9341/ILI9488.
    // Komendy producenta (0xF0 odblokowanie, 0xE8, gamma ...) zmieniaja tylko analogowe ustawienia panelu - pomijane.
    void onParam(uint8_t cmd, uint8_t index, uint8_t value) override {
        MipiDcsDriver::onParam(cmd, index, value);
        if (cmd == 0xB6 && index == 1) setScanMirror(value & 0x20, value & 0x40);
    }

public:
    // Minimal start sequence (16-bit colour, as TFT_eSPI) + test image.
    // Minimalna sekwencja startowa (kolor 16 bit, jak TFT_eSPI) + obraz testowy.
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
