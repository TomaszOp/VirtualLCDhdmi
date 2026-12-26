#pragma once

#include <stdint.h>

class VirtualLcd;

// HdmiOutput - HDMI/DVI output (RP2350 HSTX, Adafruit DVI HSTX, DVHSTXScanline). Static class: every line
// is built in an interrupt directly from the emulator FrameBuffer; also shows the boot screen.
// HdmiOutput - wyjscie HDMI/DVI (HSTX RP2350, Adafruit DVI HSTX, DVHSTXScanline). Klasa statyczna: kazda linia
// jest skladana w przerwaniu wprost z FrameBuffer emulatora; pokazuje tez ekran startowy.
// Wyjscie HDMI (DVI z bloku HSTX RP2350) przez biblioteke Adafruit DVI HSTX w trybie DVHSTXScanline:
// bez bufora ramki 640x480 - w przerwaniu kazdej linii obraz jest skladany wprost z FrameBuffer emulatora
// (skala calkowita, wysrodkowanie, ramka, obrot 0/90/180/270, inwersja, ekran wylaczony = czarny).
//
// Kolejnosc startu: create() PRZED PioSpiCapture::begin() - konstruktor biblioteki zajmuje kanaly DMA 0-2.
// begin() wolac na rdzeniu 0: przerwanie linii (DMA_IRQ_2) dziala na rdzeniu, ktory je uruchomil.
class HdmiOutput {
public:
    // Creates the library object (claims DMA 0-2) - call before SPI capture.
    // Tworzy obiekt biblioteki (zajmuje DMA 0-2) - wolac przed przechwytywaniem SPI.
    // width: 640 (640x480@60) albo 720 (720x480@60).
    static bool create(uint16_t width);
    // Starts HSTX with the line callback on the calling core.
    // Startuje HSTX z funkcja linii na wolajacym rdzeniu.
    static bool begin(VirtualLcd& lcd);

    // Image rotation.
    // Obrot obrazu.
    // Ustawienia widoku - zmiana dziala od nastepnej klatki.
    static void setRotation(uint16_t degrees);  // 0, 90, 180, 270
    // Image scale.
    // Skala obrazu.
    static void setScale(uint8_t scale);        // 0 = dopasuj, 1..4
    // Border colour.
    // Kolor ramki.
    static void setBorder(uint16_t rgb565);
    // Aspect correction 1.33: squeezes the image horizontally to 3/4 for monitors that stretch 4:3 to 16:9.
    // Korekta proporcji 1,33: sciska obraz w poziomie do 3/4 dla monitorow rozciagajacych 4:3 do 16:9.
    static void setAspect(bool on);
    // Zoom 1.33: enlarges the image 4/3 in both axes (e.g. 480x320 -> 640x426), nearest neighbour.
    // Separate from the aspect correction; both can be on (then x = scale, y = scale * 4/3).
    // Powiekszenie 1,33: powieksza obraz 4/3 w obu osiach (np. 480x320 -> 640x426), najblizszy sasiad.
    // Niezalezne od korekty proporcji; mozna wlaczyc oba (wtedy x = skala, y = skala * 4/3).
    static void setZoom(bool on);

    // Clears the boot screen bitmap.
    // Czysci bitmape ekranu startowego.
    // Ekran startowy "czekam na sygnal": tekst (font 5x7, tylko wielkie litery, cyfry i : - . ! /) w bitmapie
    // 320x140 pokazywanej w skali 2x. Wiersz tekstu = 10 px bitmapy (14 wierszy), size 1..2.
    // Znika sam przy pierwszych bajtach SPI (albo setWaiting(false), np. obraz testowy).
    static void splashClear();
    // Writes a text row into the boot screen bitmap.
    // Wpisuje wiersz tekstu do bitmapy ekranu startowego.
    static void splashText(uint8_t row, const char* text, uint16_t color, uint8_t size = 1, bool center = false);
    // Like splashText, on a filled bar in the given colour (selected menu row).
    // Jak splashText, na wypelnionym pasku w podanym kolorze (wybrany wiersz menu).
    static void splashTextInverse(uint8_t row, const char* text, uint16_t color, uint8_t size = 1);
    // Fills a rectangle of the bitmap (pixels). Colour is per row: rows with text keep the colour of the text.
    // Wypelnia prostokat bitmapy (piksele). Kolor jest wspolny dla wiersza: wiersze z tekstem zachowuja jego kolor.
    static void splashFill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
    // Shows/hides the boot screen.
    // Pokazuje/ukrywa ekran startowy.
    static void setWaiting(bool waiting);
    // Is the boot screen shown?
    // Czy ekran startowy jest widoczny?
    static bool waiting();
    // Shows/hides the button menu: the same bitmap, but SPI data does not hide it.
    // Pokazuje/ukrywa menu na przyciskach: ta sama bitmapa, ale dane SPI jej nie zdejmuja.
    static void setMenu(bool on);

    // Core 0 loop: recomputes geometry after changes, ends the boot screen on SPI data.
    // Petla rdzenia 0: przelicza geometrie po zmianach, konczy ekran startowy przy danych SPI.
    // Rdzen 0, z loop(): przelicza geometrie po zmianie sterownika/panelu/ustawien.
    static void poll();

    // Output width (640/720).
    // Szerokosc wyjscia (640/720).
    static uint16_t width();
    // Output height (480).
    // Wysokosc wyjscia (480).
    static uint16_t height();
    // Frames sent since start.
    // Klatki wyslane od startu.
    static uint32_t frameCount();
    // Scale actually used (0 = no image).
    // Faktycznie uzyta skala (0 = brak obrazu).
    static uint8_t activeScale();  // skala faktycznie uzyta (po "dopasuj")
    // Is zoom 1.33 actually applied (it is skipped when the image would not fit)?
    // Czy powiekszenie 1,33 jest faktycznie uzyte (pomijane, gdy obraz by sie nie zmiescil)?
    static bool activeZoom();
    // Longest line callback time since the last call, in us.
    // Najdluzszy czas funkcji linii od ostatniego wywolania, w us.
    // Czas funkcji linii (us): najdluzszy od ostatniego odczytu - pomiar obciazenia rdzenia 0.
    static uint32_t takeMaxLineUs();
};
