#pragma once

#include <stddef.h>
#include <stdint.h>

class FrameBuffer;

// PanelSize - one panel size sold with a controller: visible window inside controller memory.
// PanelSize - jeden rozmiar panelu z danym sterownikiem: widoczne okno w pamieci sterownika.
// Rozdzielczosc panelu: widoczne okno w pamieci obrazu sterownika (orientacja natywna, wspolrzedne
// po uwzglednieniu lustra panelu - takie jak w FrameBuffer). Biblioteki dodaja to przesuniecie
// w CASET/RASET (np. "colstart/rowstart" w Adafruit, TFT_eSPI).
struct PanelSize {
    // Name shown in the console, e.g. "135x240".
    // Nazwa w konsoli, np. "135x240".
    const char* name;  // np. "135x240"
    // Visible width.
    // Widoczna szerokosc.
    uint16_t width;
    // Visible height.
    // Widoczna wysokosc.
    uint16_t height;
    // Window offset X (colstart).
    // Przesuniecie okna X (colstart).
    uint16_t x;  // przesuniecie okna w pamieci
    // Window offset Y (rowstart).
    // Przesuniecie okna Y (rowstart).
    uint16_t y;
    // Round panel.
    // Okragly panel.
    bool round = false;  // okragly panel (np. GC9A01) - podglad na stronie z okragla maska
    // Panel colour order override: 1 BGR, 0 RGB, -1 controller default.
    // Kolejnosc kolorow panelu: 1 BGR, 0 RGB, -1 domyslna sterownika.
    // Cechy zalezne od panelu, nie od ukladu (ST7735: ta sama kosc z roznymi szybami); -1 = cecha sterownika.
    int8_t bgr = -1;       // 1: panel BGR (biblioteka ustawia bit BGR w MADCTL), 0: RGB
    // IPS override: 1 inverted, 0 normal, -1 controller default.
    // Cecha IPS: 1 odwrocony, 0 zwykly, -1 domyslna sterownika.
    int8_t inverted = -1;  // 1: panel IPS z odwroconymi kolorami (biblioteka wysyla INVON), 0: zwykly
};

// LcdDriver - abstract emulated LCD controller: receives commands/data and draws into a FrameBuffer.
// LcdDriver - abstrakcyjny emulowany sterownik LCD: odbiera komendy/dane i rysuje w FrameBuffer.
// Klasa bazowa emulowanego sterownika LCD.
// Dostaje strumien bajtow z przechwytywania SPI rozdzielony linia D/C
// (komenda / dane) i rysuje w FrameBuffer.
class LcdDriver {
public:
    // Virtual destructor.
    // Wirtualny destruktor.
    virtual ~LcdDriver() = default;

    // Controller name.
    // Nazwa sterownika.
    virtual const char* name() const = 0;
    // Memory width in native orientation.
    // Szerokosc pamieci w orientacji natywnej.
    // Rozmiar pamieci obrazu sterownika (orientacja natywna panelu).
    virtual uint16_t nativeWidth() const = 0;
    // Memory height in native orientation.
    // Wysokosc pamieci w orientacji natywnej.
    virtual uint16_t nativeHeight() const = 0;

    // Sets the target frame buffer.
    // Ustawia docelowy bufor obrazu.
    void attach(FrameBuffer* fb) { fb_ = fb; }
    // Selected panel (may override traits).
    // Wybrany panel (moze zmienic cechy).
    // Wybrany panel - przed reset(); sterownik moze przyjac z niego cechy (PanelSize::bgr, inverted).
    virtual void setPanel(const PanelSize&) {}

    // Hardware/software reset: state as after power-up.
    // Reset sprzetowy/programowy: stan jak po wlaczeniu.
    // Reset sprzetowy (pin RST) albo programowy.
    virtual void reset() = 0;
    // Command byte.
    // Bajt komendy.
    virtual void command(uint8_t cmd) = 0;
    // Data bytes (parameters or pixels).
    // Bajty danych (parametry albo piksele).
    virtual void data(const uint8_t* bytes, size_t len) = 0;

    // Display on and awake.
    // Ekran wlaczony i nieuspiony.
    // Stan pokazywany na stronie (efektywny, z uwzglednieniem cech panelu).
    virtual bool displayOn() const = 0;
    // Effective colour inversion.
    // Efektywna inwersja kolorow.
    virtual bool inverted() const = 0;

    // Draws a test image without another microcontroller.
    // Rysuje obraz testowy bez drugiego mikrokontrolera.
    // Sekwencja startowa typowej biblioteki i obraz testowy w widocznym oknie panelu.
    virtual void testInit(const PanelSize& panel) = 0;

protected:
    // Target frame buffer.
    // Docelowy bufor obrazu.
    FrameBuffer* fb_ = nullptr;
};
