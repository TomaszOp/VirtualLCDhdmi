#pragma once

#include <memory>

#include "Backlight.h"
#include "FrameBuffer.h"
#include "capture/PioSpiCapture.h"
#include "drivers/LcdDriver.h"
#include "pico/mutex.h"
#include "test/DemoSender.h"
#include "test/LoopbackTester.h"
#include "test/TestLog.h"

// VirtualLcdConfig - start parameters of the emulator (from main.cpp and saved settings).
// VirtualLcdConfig - parametry startowe emulatora (z main.cpp i zapisanych ustawien).
struct VirtualLcdConfig {
    // Emulator input pins (MOSI, D/C, SCK, CS consecutive + RST).
    // Piny wejsciowe emulatora (MOSI, D/C, SCK, CS kolejne + RST).
    SpiPins pins;
    // Controller name.
    // Nazwa sterownika.
    const char* driver;      // nazwa sterownika, np. "ILI9341"
    // Panel resolution name.
    // Nazwa rozdzielczosci panelu.
    const char* resolution;  // rozdzielczosc panelu z listy sterownika, np. "135x240"; pusta = pierwsza
    // LED pin (odd GPIO), -1 = none.
    // Pin LED (nieparzysty GPIO), -1 = brak.
    int backlightPin;        // pin LED wyswietlacza (nieparzysty GPIO), -1 = brak
    // Ignore the LED pin.
    // Pomijaj pin LED.
    bool ignoreBacklight;    // pomin pin LED - podswietlenie zawsze 100 %
    // Self-test sender pins.
    // Piny nadajnika autotestu.
    LoopbackPins loopbackPins;  // nadajnik testow (test petli, demo); sck = -1: wylaczony
};

// VirtualLcdStatus - snapshot of the emulator state for "status", HDMI and tests.
// VirtualLcdStatus - migawka stanu emulatora dla "status", HDMI i testow.
struct VirtualLcdStatus {
    // Current controller name.
    // Nazwa biezacego sterownika.
    const char* driver;
    // Current panel name.
    // Nazwa biezacego panelu.
    const char* resolution;
    // Visible panel window size.
    // Rozmiar widocznego okna panelu.
    uint16_t width;   // widoczne okno panelu
    uint16_t height;
    // Window position in controller memory.
    // Polozenie okna w pamieci sterownika.
    uint16_t offsetX;  // polozenie okna w pamieci obrazu sterownika
    uint16_t offsetY;
    // Round panel (GC9A01).
    // Okragly panel (GC9A01).
    bool round;  // okragly panel
    // Display on (DISPON and not sleeping).
    // Ekran wlaczony (DISPON i nie uspiony).
    bool displayOn;
    // Effective colour inversion (INVON vs panel type).
    // Efektywna inwersja kolorow (INVON wzgledem typu panelu).
    bool inverted;
    // Brightness used for display, 0..100 %.
    // Jasnosc do wyswietlania, 0..100 %.
    uint8_t backlight;          // jasnosc podgladu 0..100 % (100, gdy pin LED pomijany)
    // Brightness measured on the LED pin.
    // Jasnosc zmierzona na pinie LED.
    uint8_t backlightMeasured;  // zmierzona na pinie LED
    // LED pin ignored.
    // Pin LED pomijany.
    bool backlightIgnored;
    // Commands received since the controller was selected.
    // Komendy odebrane od wyboru sterownika.
    uint32_t commands;
    // DISPOFF/SLPIN received (diagnostics).
    // Odebrane DISPOFF/SLPIN (diagnostyka).
    uint32_t offCommands;  // odebrane DISPOFF (0x28) i SLPIN (0x10) - diagnostyka przeklaman
    // SPI capture statistics.
    // Statystyki przechwytywania SPI.
    SpiCaptureStats capture;
};

// VirtualLcd - the central object: controller registry, current controller, frame buffer, SPI capture,
// LED measurement and test objects. Receives the decoded SPI stream (SpiSink) and passes it to the controller.
// VirtualLcd - obiekt centralny: rejestr sterownikow, biezacy sterownik, bufor obrazu, przechwytywanie SPI,
// pomiar LED i obiekty testow. Odbiera zdekodowany strumien SPI (SpiSink) i przekazuje go sterownikowi.
// Centralny punkt: wybiera sterownik, laczy przechwytywanie SPI z buforem obrazu
// i udostepnia go wyjsciu HDMI.
//
// Podzial rdzeni RP2350:
//   rdzen 0 - przerwanie linii HDMI, konsola USB, testy (beginCore0 / loopCore0),
//   rdzen 1 - tylko przechwytywanie i dekodowanie SPI (beginCore1 / loopCore1).
class VirtualLcd : public SpiSink {
public:
    // Creates the test objects and the mutex.
    // Tworzy obiekty testow i mutex.
    VirtualLcd();

    // Core 0 start: reserves the frame buffer, selects the controller, starts LED measurement, sets test pins.
    // Start na rdzeniu 0: rezerwuje bufor obrazu, wybiera sterownik, startuje pomiar LED, ustawia piny testow.
    bool beginCore0(const VirtualLcdConfig& config);
    // Core 0 loop: LED measurement, pending loopback test / demo.
    // Petla rdzenia 0: pomiar LED, zlecony test petli / demo.
    void loopCore0();
    // Core 1 start: starts PIO + DMA capture.
    // Start na rdzeniu 1: uruchamia przechwytywanie PIO + DMA.
    bool beginCore1();
    // Core 1 loop (RAM): decodes SPI and services requests from core 0.
    // Petla rdzenia 1 (RAM): dekoduje SPI i obsluguje zlecenia rdzenia 0.
    void loopCore1();

    // Changes the emulated controller and resolution (done by core 1). false = unknown name / timeout.
    // Zmienia emulowany sterownik i rozdzielczosc (wykonuje rdzen 1). false = nieznana nazwa / brak odpowiedzi.
    // Zmiana emulowanego sterownika i rozdzielczosci w locie (wykonuje ja rdzen 1 miedzy porcjami danych).
    // resolution pusta/nullptr albo nieznana = pierwsza z listy sterownika.
    bool selectDriver(const char* name, const char* resolution = nullptr);
    // Number of controllers in the registry.
    // Liczba sterownikow w rejestrze.
    static size_t driverCount();
    // Controller name by index (nullptr if out of range).
    // Nazwa sterownika wg indeksu (nullptr poza zakresem).
    static const char* driverName(size_t index);
    // Number of panel sizes of a controller.
    // Liczba rozmiarow paneli sterownika.
    static size_t panelCount(size_t driverIndex);
    // Panel size by indexes.
    // Rozmiar panelu wg indeksow.
    static const PanelSize& panel(size_t driverIndex, size_t panelIndex);
    // Finds a panel by controller and resolution name.
    // Szuka panelu wg nazwy sterownika i rozdzielczosci.
    // Rozdzielczosc z listy sterownika; nullptr = nieznany sterownik. Nieznana rozdzielczosc = pierwsza.
    static const PanelSize* findPanel(const char* driver, const char* resolution);

    // Current state (read without locking - for display only).
    // Biezacy stan (czytany bez blokady - tylko do wyswietlania).
    VirtualLcdStatus status();
    // Changed area clipped to the panel window.
    // Obszar zmian przyciety do okna panelu.
    // Tylko widoczne okno panelu, wspolrzedne wzgledem okna.
    bool takeDirty(Rect& out);
    // Marks the whole image as changed.
    // Oznacza caly obraz jako zmieniony.
    void markAllDirty() { frameBuffer_.markAllDirty(); }
    // Copies a rectangle of the visible window (window coordinates).
    // Kopiuje prostokat widocznego okna (wspolrzedne okna).
    void copyView(const Rect& r, uint16_t* dst);
    // Copies a rectangle of the whole controller memory (under mutex).
    // Kopiuje prostokat calej pamieci sterownika (pod mutexem).
    // Cala pamiec obrazu sterownika (test petli zwrotnej).
    void copyRegion(const Rect& r, uint16_t* dst);

    // Draws the test image of the current controller ("pattern" command).
    // Rysuje obraz testowy biezacego sterownika (komenda "pattern").
    // Obraz testowy wyslany przez aktualny sterownik, bez drugiego mikrokontrolera.
    void runTestPattern();
    // Turns LED pin handling off/on.
    // Wylacza/wlacza obsluge pinu LED.
    void setBacklightIgnored(bool ignore) { ignoreBacklight_ = ignore; }
    // Loopback test object.
    // Obiekt testu petli.
    LoopbackTester& loopback() { return loopback_; }
    // Demo object.
    // Obiekt dema.
    DemoSender& demo() { return demo_; }
    // Shared test log.
    // Wspolny log testow.
    TestLog& testLog() { return testLog_; }

    // Frame buffer, read directly by HDMI.
    // Bufor obrazu, czytany bezposrednio przez HDMI.
    // Dla HDMI: bufor obrazu czytany bezposrednio w przerwaniu linii. Pamiec przydzielona raz
    // (reserve), wiec wskaznik sie nie zmienia; w trakcie zmiany sterownika frameBusy() = true.
    const FrameBuffer& frameBuffer() const { return frameBuffer_; }
    // Current panel (window in controller memory).
    // Biezacy panel (okno w pamieci sterownika).
    const PanelSize* currentPanel() const { return panel_; }
    // true while the controller is being changed - HDMI draws only the background.
    // true w trakcie zmiany sterownika - HDMI rysuje wtedy tylko tlo.
    bool frameBusy() const { return frameBusy_; }
    // Counter of controller/panel changes.
    // Licznik zmian sterownika/panelu.
    // Kolejny numer zmiany sterownika/panelu - wyjscie HDMI przelicza wtedy geometrie.
    uint32_t driverSeq() const { return driverSeq_; }

    // RST falling edge: controller reset (core 1).
    // Zbocze opadajace RST: reset sterownika (rdzen 1).
    // SpiSink - wywolania tylko z rdzenia 1
    void onReset() override;
    // Command byte (D/C = 0) -> controller (core 1, RAM).
    // Bajt komendy (D/C = 0) -> sterownik (rdzen 1, RAM).
    void onCommand(uint8_t cmd) override;
    // Data bytes (D/C = 1) -> controller (core 1, RAM).
    // Bajty danych (D/C = 1) -> sterownik (rdzen 1, RAM).
    void onData(const uint8_t* bytes, size_t len) override;

private:
    // Request from core 0 to core 1.
    // Zlecenie rdzenia 0 dla rdzenia 1.
    enum class Request : uint8_t { None, SelectDriver, TestPattern };

    // Changes the controller; caller holds lock_.
    // Zmienia sterownik; wolajacy trzyma lock_.
    bool selectDriverLocked(const char* name, const char* resolution);
    // Posts a request to core 1 and waits (max 2 s).
    // Wysyla zlecenie do rdzenia 1 i czeka (maks. 2 s).
    bool request(Request r, const char* driverName);
    // Executes a pending request (core 1).
    // Wykonuje oczekujace zlecenie (rdzen 1).
    void serviceRequest();

    // Start configuration.
    // Konfiguracja startowa.
    VirtualLcdConfig config_ = {};
    // Lock for controller change / memory copy.
    // Blokada zmiany sterownika / kopiowania pamieci.
    mutex_t lock_;  // tylko na czas zmiany sterownika (bufor obrazu moze zmienic rozmiar)
    // Current controller.
    // Biezacy sterownik.
    std::unique_ptr<LcdDriver> driver_;
    // Current panel.
    // Biezacy panel.
    const PanelSize* panel_ = nullptr;
    // Image of controller memory.
    // Obraz pamieci sterownika.
    FrameBuffer frameBuffer_;
    // SPI capture (PIO + DMA).
    // Przechwytywanie SPI (PIO + DMA).
    PioSpiCapture capture_;
    // LED pin measurement.
    // Pomiar pinu LED.
    Backlight backlight_;
    // LED pin ignored.
    // Pin LED pomijany.
    volatile bool ignoreBacklight_ = true;
    // Test log.
    // Log testow.
    TestLog testLog_;
    // Loopback test.
    // Test petli.
    LoopbackTester loopback_;
    // Demo.
    // Demo.
    DemoSender demo_;
    // Command counter.
    // Licznik komend.
    uint32_t commands_ = 0;
    // DISPOFF/SLPIN counter.
    // Licznik DISPOFF/SLPIN.
    uint32_t offCommands_ = 0;
    // Capture is running on core 1.
    // Przechwytywanie dziala na rdzeniu 1.
    volatile bool core1Ready_ = false;
    // Controller change in progress.
    // Trwa zmiana sterownika.
    volatile bool frameBusy_ = false;
    // Controller change counter.
    // Licznik zmian sterownika.
    volatile uint32_t driverSeq_ = 0;
    // Pending request.
    // Oczekujace zlecenie.
    volatile Request request_ = Request::None;
    // Request parameter: controller name.
    // Parametr zlecenia: nazwa sterownika.
    char requestDriver_[16] = {};
    // Request parameter: resolution.
    // Parametr zlecenia: rozdzielczosc.
    char requestRes_[16] = {};
    // Request result.
    // Wynik zlecenia.
    volatile bool requestResult_ = false;
};
