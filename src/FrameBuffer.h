#pragma once

#include <stddef.h>
#include <stdint.h>

#include "pico/critical_section.h"

// Rect - rectangle with inclusive coordinates (x1, y1 belong to it).
// Rect - prostokat, wspolrzedne wlacznie (x1, y1 naleza do niego).
// Prostokat (wspolrzedne wlacznie).
struct Rect {
    // Left, top, right, bottom.
    // Lewo, gora, prawo, dol.
    uint16_t x0, y0, x1, y1;
    // Width in pixels.
    // Szerokosc w pikselach.
    uint16_t width() const { return x1 - x0 + 1; }
    // Height in pixels.
    // Wysokosc w pikselach.
    uint16_t height() const { return y1 - y0 + 1; }
};

// FrameBuffer - RGB565 image of the emulated controller memory in SRAM.
// Written by the controller on core 1, read by HDMI (core 0 interrupt) and the loopback test.
// Tracks the changed rectangle (dirty area).
// FrameBuffer - obraz pamieci emulowanego sterownika w RGB565 w SRAM.
// Zapisuje go sterownik na rdzeniu 1, czyta HDMI (przerwanie rdzenia 0) i test petli.
// Sledzi zmieniony prostokat (obszar zmian).
// Obraz wyswietlacza w RGB565 (wewnetrzna SRAM) + sledzenie zmienionego obszaru.
// Zapis pikseli bez blokady (rdzen 1), obszar zmian pod sekcja krytyczna (wspolna dla obu rdzeni).
class FrameBuffer {
public:
    // Initialises the critical section.
    // Inicjuje sekcje krytyczna.
    FrameBuffer();
    // Frees the memory.
    // Zwalnia pamiec.
    ~FrameBuffer();

    // Sets the size (uses reserved memory if large enough), clears to black, marks all dirty.
    // Ustawia rozmiar (korzysta z zarezerwowanej pamieci, gdy wystarcza), czysci na czarno, oznacza calosc jako zmieniona.
    // Zmiana rozmiaru korzysta z istniejacej pamieci, gdy wystarcza - bez zwalniania (patrz reserve()).
    bool begin(uint16_t width, uint16_t height);
    // Allocates memory for the given number of pixels once (no-op if already enough).
    // Przydziela raz pamiec na podana liczbe pikseli (nic nie robi, gdy juz wystarcza).
    // Przydziela pamiec na najwiekszy obraz z gory: przy zmianie sterownika malloc mniejszego bufora
    // i potem wiekszego zawodzi po fragmentacji sterty (WiFi, LittleFS zajmuja zwolniona reszte).
    bool reserve(size_t pixels);
    // Frees the memory and resets the size.
    // Zwalnia pamiec i zeruje rozmiar.
    void end();

    // Current width.
    // Aktualna szerokosc.
    uint16_t width() const { return width_; }
    // Current height.
    // Aktualna wysokosc.
    uint16_t height() const { return height_; }
    // Pointer to pixel (0,0); rows follow each other, stride = width().
    // Wskaznik na piksel (0,0); wiersze jeden po drugim, krok = width().
    const uint16_t* pixels() const { return pixels_; }

    // Writes one pixel (no bounds check).
    // Zapisuje jeden piksel (bez sprawdzania zakresu).
    inline void setPixel(uint16_t x, uint16_t y, uint16_t color) { pixels_[y * width_ + x] = color; }
    // Pointer to the start of row y.
    // Wskaznik na poczatek wiersza y.
    inline uint16_t* row(uint16_t y) { return pixels_ + y * width_; }
    // Fills the whole image with one colour.
    // Wypelnia caly obraz jednym kolorem.
    void fill(uint16_t color);

    // Extends the changed area by r (thread-safe).
    // Powieksza obszar zmian o r (bezpieczne dla obu rdzeni).
    void markDirty(const Rect& r);
    // Marks the whole image as changed.
    // Oznacza caly obraz jako zmieniony.
    void markAllDirty();
    // Returns and clears the changed area. false = nothing changed.
    // Zwraca i czysci obszar zmian. false = nic sie nie zmienilo.
    // Zwraca zmieniony obszar i go czysci. false = nic sie nie zmienilo.
    bool takeDirty(Rect& out);

private:
    // Pixel memory.
    // Pamiec pikseli.
    uint16_t* pixels_ = nullptr;
    // Allocated capacity in pixels.
    // Przydzielona pojemnosc w pikselach.
    size_t capacity_ = 0;  // pikseli w przydzielonej pamieci
    // Current size.
    // Aktualny rozmiar.
    uint16_t width_ = 0;
    uint16_t height_ = 0;
    // Is there a changed area?
    // Czy jest obszar zmian?
    bool dirty_ = false;
    // The changed area (valid when dirty_).
    // Obszar zmian (wazny, gdy dirty_).
    Rect dirtyRect_ = {};
    // Protects dirty_/dirtyRect_ between cores.
    // Chroni dirty_/dirtyRect_ miedzy rdzeniami.
    critical_section_t lock_;
};
