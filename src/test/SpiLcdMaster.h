#pragma once

#include <stddef.h>
#include <stdint.h>

#include "drivers/LcdDriver.h"
#include "hardware/spi.h"

// LoopbackPins - pins of the self-test sender (hardware SPI), wired to the emulator inputs.
// LoopbackPins - piny nadajnika autotestu (sprzetowe SPI), polaczone przewodami z wejsciami emulatora.
// Piny nadajnika testowego - musza byc inne niz piny emulatora, laczy sie je przewodami.
// SCK i MOSI musza nalezec do jednego sprzetowego SPI (np. SPI1: SCK GP10, TX GP11).
struct LoopbackPins {
    int sck;   // polaczyc z SpiPins.sck
    int mosi;  // z SpiPins.mosi
    int dc;    // z SpiPins.dc
    int cs;    // z SpiPins.cs
    int rst;   // z SpiPins.rst, -1 = brak
};

// LcdInitCmd - one step of a library start sequence.
// LcdInitCmd - jeden krok sekwencji startowej biblioteki.
struct LcdInitCmd {
    // Command.
    // Komenda.
    uint8_t cmd;
    // Number of parameters.
    // Liczba parametrow.
    uint8_t len;
    // Parameters.
    // Parametry.
    uint8_t params[16];  // najdluzsze: gamma ST7735 (0xE0, 0xE1)
    // Delay after the command.
    // Opoznienie po komendzie.
    uint16_t delayMs;
};

// LcdProfile - how a typical library drives a controller: init sequence, size, MADCTL for rotation 0/1.
// LcdProfile - jak typowa biblioteka steruje sterownikiem: sekwencja startowa, rozmiar, MADCTL dla rotacji 0/1.
// Sekwencja startowa i ustawienia typowej biblioteki dla danego sterownika.
struct LcdProfile {
    // Controller name (as in VirtualLcd).
    // Nazwa sterownika (jak w VirtualLcd).
    const char* driver;
    // Init sequence.
    // Sekwencja startowa.
    const LcdInitCmd* init;
    // Steps in the sequence.
    // Liczba krokow sekwencji.
    size_t initCount;
    // Memory width.
    // Szerokosc pamieci.
    uint16_t width;
    // Memory height.
    // Wysokosc pamieci.
    uint16_t height;
    uint8_t madctlRot0;  // MADCTL dla rotacji 0 (jak w bibliotece Adafruit)
    uint8_t madctlRot1;  // MADCTL dla rotacji 1 (pozioma, obrot w prawo)
    // Bytes per pixel sent by the library: 2 (RGB565) or 3 (18 bit, e.g. ILI9488 over SPI).
    // Bajty na piksel wysylane przez biblioteke: 2 (RGB565) albo 3 (18 bit, np. ILI9488 po SPI).
    uint8_t bytesPerPixel = 2;

    // Profile by controller name, nullptr = none.
    // Profil wg nazwy sterownika, nullptr = brak.
    static const LcdProfile* find(const char* driver);
    // MADCTL with the BGR bit adjusted for the panel.
    // MADCTL z bitem BGR dopasowanym do panelu.
    // MADCTL z bitem BGR wg panelu (gdy panel go okresla), jak ustawilaby biblioteka.
    static uint8_t madctlFor(uint8_t madctl, const PanelSize& panel);
    // Number of profiles.
    // Liczba profili.
    static size_t count();
    // Profile by index.
    // Profil wg indeksu.
    static const LcdProfile& at(size_t i);
};

// SpiLcdMaster - hardware SPI master imitating an LCD library (TFT_eSPI style: CS low for the whole
// sequence, D/C switched between command and data). Used by the loopback test and the demo.
// SpiLcdMaster - sprzetowe SPI master udajace biblioteke LCD (styl TFT_eSPI: CS nisko przez cala
// sekwencje, D/C przelaczane miedzy komenda a danymi). Uzywa go test petli i demo.
// Nadajnik (sprzetowe SPI w trybie master) udajacy biblioteke LCD na mikrokontrolerze z programem.
// Transmisja w stylu TFT_eSPI: CS trzymany nisko przez cala sekwencje,
// D/C przelaczany miedzy komenda a danymi.
class SpiLcdMaster {
public:
    // Size of the transmit buffer.
    // Rozmiar bufora nadawczego.
    static constexpr size_t kTxBufSize = 4096;

    // Releases SPI and pins.
    // Zwalnia SPI i piny.
    ~SpiLcdMaster() { close(); }

    // Starts SPI on the pins at the given clock; returns the real clock or 0.
    // Startuje SPI na pinach z podanym zegarem; zwraca faktyczny zegar albo 0.
    // Zwraca rzeczywisty zegar SPI (dzielnik z zegara peryferiow) albo 0 przy bledzie.
    uint32_t open(const LoopbackPins& pins, uint32_t clockHz);
    // Stops SPI, pins back to inputs.
    // Zatrzymuje SPI, piny z powrotem jako wejscia.
    void close();

    // Function called while sending/waiting (keeps the console alive).
    // Funkcja wolana w czasie wysylania/czekania (konsola dziala dalej).
    // Wywolywane miedzy porcjami danych i w czasie czekania - rdzen 0 obsluguje wtedy WiFi i strone.
    static void setIdleHook(void (*hook)(void*), void* arg) {
        idleHook_ = hook;
        idleArg_ = arg;
    }
    // Calls the idle hook.
    // Wywoluje funkcje bezczynnosci.
    static void idle() {
        if (idleHook_) idleHook_(idleArg_);
    }
    // Waits, calling idle().
    // Czeka, wywolujac idle().
    static void waitMs(uint32_t ms);

    // Pulses RST and selects the display.
    // Impuls RST i wybor wyswietlacza.
    void hardwareReset();  // RST, potem CS nisko
    // Sends the profile init sequence + panel traits.
    // Wysyla sekwencje startowa profilu + cechy panelu.
    void init(const LcdProfile& p, const PanelSize& panel);
    // Sets CS.
    // Ustawia CS.
    void select(bool active);  // CS

    // Command (D/C = 0) with optional parameters.
    // Komenda (D/C = 0) z opcjonalnymi parametrami.
    void command(uint8_t cmd, const uint8_t* params = nullptr, size_t len = 0);
    // Data bytes (D/C = 1).
    // Bajty danych (D/C = 1).
    void data(const uint8_t* bytes, size_t len);
    // Window offset added in window() (colstart/rowstart).
    // Przesuniecie okna dodawane w window() (colstart/rowstart).
    // Przesuniecie okna panelu w pamieci sterownika, dodawane w window() (jak colstart/rowstart w bibliotekach).
    void setOrigin(uint16_t x, uint16_t y) {
        originX_ = x;
        originY_ = y;
    }
    // CASET + RASET.
    // CASET + RASET.
    void window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
    // Fills a rectangle with one colour.
    // Wypelnia prostokat jednym kolorem.
    void fillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
    // Sends RGB565 pixels (big-endian on the wire).
    // Wysyla piksele RGB565 (big-endian na linii).
    // Piksele RGB565 (zamiana na big-endian przy wysylce).
    void pushPixels(const uint16_t* pixels, size_t count);
    // Window + RAMWR + pixels.
    // Okno + RAMWR + piksele.
    void pushImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t* pixels);

    // Transmit buffer for callers.
    // Bufor nadawczy dla wolajacych.
    uint8_t* txBuf() { return txBuf_; }
    // Bytes sent since open().
    // Bajty wyslane od open().
    uint32_t bytesSent() const { return bytesSent_; }
    // Bytes per pixel of the current profile (set by init()).
    // Bajty na piksel biezacego profilu (ustawiane przez init()).
    uint8_t bytesPerPixel() const { return bpp_; }
    // Encodes an RGB565 colour as 2 bytes (big-endian) or 3 bytes (18 bit: R, G, B); returns bpp.
    // Koduje kolor RGB565 jako 2 bajty (big-endian) albo 3 bajty (18 bit: R, G, B); zwraca bpp.
    static size_t encode(uint8_t* dst, uint16_t color, uint8_t bpp) {
        if (bpp == 3) {
            dst[0] = (color >> 8) & 0xF8;
            dst[1] = (color >> 3) & 0xFC;
            dst[2] = color << 3;
            return 3;
        }
        dst[0] = color >> 8;
        dst[1] = color;
        return 2;
    }

private:
    // Pins in use.
    // Uzywane piny.
    LoopbackPins pins_ = {-1, -1, -1, -1, -1};
    // Hardware SPI instance.
    // Instancja sprzetowego SPI.
    spi_inst_t* spi_ = nullptr;
    // Transmit buffer (malloc in open()).
    // Bufor nadawczy (malloc w open()).
    uint8_t* txBuf_ = nullptr;
    // Idle hook.
    // Funkcja bezczynnosci.
    static void (*idleHook_)(void*);
    // Its argument.
    // Jej argument.
    static void* idleArg_;
    // Byte counter.
    // Licznik bajtow.
    uint32_t bytesSent_ = 0;
    // Window offset.
    // Przesuniecie okna.
    uint16_t originX_ = 0, originY_ = 0;
    // Bytes per pixel (2 or 3).
    // Bajty na piksel (2 albo 3).
    uint8_t bpp_ = 2;
};
