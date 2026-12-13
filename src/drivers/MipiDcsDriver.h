#pragma once

#include "LcdDriver.h"

// MipiDcsDriver - common logic of MIPI DCS controllers: window, pixel writes, MADCTL, COLMOD, on/off, inversion.
// Concrete controllers only set panel traits, panel sizes and vendor commands.
// MipiDcsDriver - wspolna logika sterownikow MIPI DCS: okno, zapis pikseli, MADCTL, COLMOD, wl./wyl., inwersja.
// Konkretne sterowniki ustawiaja tylko cechy panelu, rozmiary paneli i komendy producenta.
// Wspolna czesc sterownikow zgodnych z MIPI DCS (ILI9341, ST7789, ST7735, ILI9488...):
// CASET/RASET/RAMWR, MADCTL (obrot, lustro, BGR), COLMOD (16/18 bit), INVON, DISPON.
class MipiDcsDriver : public LcdDriver {
public:
    // PanelTraits - physical panel features that libraries compensate with MADCTL/INVON.
    // PanelTraits - cechy fizycznego panelu, ktore biblioteki kompensuja przez MADCTL/INVON.
    // Cechy fizycznego panelu, ktore biblioteki kompensuja ustawieniami MADCTL/INVON.
    struct PanelTraits {
        uint16_t width;      // pamiec obrazu, orientacja natywna
        uint16_t height;
        bool bgr;            // panel ma kolejnosc BGR
        bool mirrorX;        // panel zamontowany w lustrze w osi X
        bool inverted;       // panel IPS: kolory odwrocone bez INVON
        bool mirrorY = false;  // panel w lustrze w osi Y (ST7735: biblioteki w rotacji 0 wysylaja MX | MY)
    };

    // Constructor with panel traits.
    // Konstruktor z cechami panelu.
    explicit MipiDcsDriver(const PanelTraits& traits) : panel_(traits) {}

    // Memory width.
    // Szerokosc pamieci.
    uint16_t nativeWidth() const override { return panel_.width; }
    // Memory height.
    // Wysokosc pamieci.
    uint16_t nativeHeight() const override { return panel_.height; }

    // Takes BGR/IPS overrides from the panel.
    // Przyjmuje cechy BGR/IPS z panelu.
    void setPanel(const PanelSize& p) override {
        if (p.bgr >= 0) panel_.bgr = p.bgr;
        if (p.inverted >= 0) panel_.inverted = p.inverted;
    }
    // Power-up state: display off, sleeping, 18-bit colour, full window.
    // Stan po wlaczeniu: ekran wylaczony, uspiony, kolor 18 bit, pelne okno.
    void reset() override;
    // Handles a command (RAM).
    // Obsluguje komende (RAM).
    void command(uint8_t cmd) override;
    // Parameters or pixels of the current command (RAM).
    // Parametry albo piksele biezacej komendy (RAM).
    void data(const uint8_t* bytes, size_t len) override;

    // DISPON and SLPOUT received.
    // Odebrano DISPON i SLPOUT.
    bool displayOn() const override { return displayOn_ && !sleeping_; }
    // INVON combined with the IPS trait.
    // INVON polaczone z cecha IPS.
    bool inverted() const override { return invertOn_ != panel_.inverted; }

protected:
    // Standard MIPI DCS commands.
    // Standardowe komendy MIPI DCS.
    enum : uint8_t {
        CMD_SWRESET = 0x01,
        CMD_SLPIN = 0x10,
        CMD_SLPOUT = 0x11,
        CMD_INVOFF = 0x20,
        CMD_INVON = 0x21,
        CMD_DISPOFF = 0x28,
        CMD_DISPON = 0x29,
        CMD_CASET = 0x2A,
        CMD_RASET = 0x2B,
        CMD_RAMWR = 0x2C,
        CMD_MADCTL = 0x36,
        CMD_COLMOD = 0x3A,
        CMD_RAMWRC = 0x3C,
    };
    // MADCTL bits.
    // Bity MADCTL.
    enum : uint8_t { MADCTL_MY = 0x80, MADCTL_MX = 0x40, MADCTL_MV = 0x20, MADCTL_BGR = 0x08 };

    // Parameter byte of a non-pixel command; override for vendor commands.
    // Bajt parametru komendy innej niz piksele; nadpisz dla komend producenta.
    // Parametr komendy innej niz zapis pikseli. Klasy pochodne moga obsluzyc wlasne komendy.
    virtual void onParam(uint8_t cmd, uint8_t index, uint8_t value);

    // Scan direction set by a vendor command (independent of MADCTL).
    // Kierunek skanowania ustawiany komenda producenta (niezalezny od MADCTL).
    // Kierunek skanowania panelu ustawiany komenda producenta (np. ILI9341 0xB6: SS i GS).
    // Odwraca obraz niezaleznie od MADCTL - LovyanGFX tak obraca ILI9341 zamiast przez MX.
    void setScanMirror(bool x, bool y);

    // testInit helper: command + parameters.
    // Pomocnik testInit: komenda + parametry.
    // Pomocnicze dla testInit(): wysylka komendy z parametrami i prostokata w jednym kolorze.
    void send(uint8_t cmd, const uint8_t* params = nullptr, size_t len = 0);
    // testInit helper: one-colour rectangle.
    // Pomocnik testInit: prostokat w jednym kolorze.
    void testFillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
    // Draws colour bars, grey bars and an orientation marker in the panel window.
    // Rysuje pasy kolorow, szare paski i znacznik orientacji w oknie panelu.
    void testPattern(const PanelSize& panel);

    // Panel traits.
    // Cechy panelu.
    PanelTraits panel_;

private:
    // Applies MADCTL (rotation, mirror, BGR).
    // Stosuje MADCTL (obrot, lustro, BGR).
    void setMadctl(uint8_t value);
    // RAMWR/RAMWRC: start or continue pixel writing.
    // RAMWR/RAMWRC: poczatek albo kontynuacja zapisu pikseli.
    void startRamWrite(bool restart);
    // Converts bytes to pixels (16/18 bit) and writes them.
    // Zamienia bajty na piksele (16/18 bit) i je zapisuje.
    void writePixels(const uint8_t* bytes, size_t len);
    // Writes one pixel at the cursor and advances it within the window.
    // Zapisuje jeden piksel pod kursorem i przesuwa go w oknie.
    inline void putPixel(uint16_t color);

    // Current command.
    // Biezaca komenda.
    uint8_t cmd_ = 0;
    // Index of the next parameter.
    // Indeks nastepnego parametru.
    uint8_t paramIndex_ = 0;
    // Collected parameters (CASET/RASET).
    // Zebrane parametry (CASET/RASET).
    uint8_t params_[4] = {};

    // Current window.
    // Biezace okno.
    uint16_t colStart_ = 0, colEnd_ = 0, rowStart_ = 0, rowEnd_ = 0;
    // Write cursor.
    // Kursor zapisu.
    uint16_t col_ = 0, row_ = 0;
    // Last MADCTL.
    // Ostatni MADCTL.
    uint8_t madctl_ = 0;
    // Effective addressing: row/column swap, mirrors, R/B swap.
    // Efektywne adresowanie: zamiana wierszy/kolumn, lustra, zamiana R/B.
    bool mv_ = false, mirrorX_ = false, mirrorY_ = false, swapRB_ = false;
    // Mirror from vendor scan-direction command.
    // Lustro z komendy producenta (kierunek skanowania).
    bool scanMirrorX_ = false, scanMirrorY_ = false;
    // 2 (16 bit) or 3 (18 bit).
    // 2 (16 bit) albo 3 (18 bit).
    uint8_t bytesPerPixel_ = 3;
    // Partial pixel between data chunks.
    // Niepelny piksel miedzy porcjami danych.
    uint8_t pixelBuf_[3] = {};
    // Bytes in pixelBuf_.
    // Bajty w pixelBuf_.
    uint8_t pixelBytes_ = 0;

    // DISPON state.
    // Stan DISPON.
    bool displayOn_ = false;
    // SLPIN state.
    // Stan SLPIN.
    bool sleeping_ = true;
    // INVON state.
    // Stan INVON.
    bool invertOn_ = false;
};
