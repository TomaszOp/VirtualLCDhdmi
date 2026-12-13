#pragma once

#include <stddef.h>
#include <stdint.h>

// SpiSink - receiver of the decoded display SPI stream (implemented by VirtualLcd).
// SpiSink - odbiorca zdekodowanego strumienia SPI wyswietlacza (implementuje go VirtualLcd).
// Odbiorca zdekodowanego strumienia SPI wyswietlacza.
class SpiSink {
public:
    // Virtual destructor.
    // Wirtualny destruktor.
    virtual ~SpiSink() = default;
    // Called on a falling edge of RST.
    // Wolane przy zboczu opadajacym RST.
    virtual void onReset() = 0;                                // zbocze opadajace na RST
    // One command byte (D/C = 0).
    // Jeden bajt komendy (D/C = 0).
    virtual void onCommand(uint8_t cmd) = 0;                   // bajt przy D/C = 0
    // A chunk of data bytes (D/C = 1).
    // Porcja bajtow danych (D/C = 1).
    virtual void onData(const uint8_t* bytes, size_t len) = 0; // bajty przy D/C = 1
};

// SpiPins - emulator input pins. MOSI, D/C, SCK, CS must be consecutive GPIOs.
// SpiPins - piny wejsciowe emulatora. MOSI, D/C, SCK, CS musza byc kolejnymi GPIO.
// Piny emulatora. MOSI, D/C, SCK, CS musza byc kolejnymi GPIO (od mosi) - tak czyta je PIO.
struct SpiPins {
    // Data line, first pin of the PIO group.
    // Linia danych, pierwszy pin grupy PIO.
    int mosi;  // = base
    // Data/command line.
    // Linia dane/komenda.
    int dc;    // base + 1
    // SPI clock.
    // Zegar SPI.
    int sck;   // base + 2
    // Chip select (active low).
    // Wybor ukladu (aktywny niski).
    int cs;    // base + 3
    // Reset line, polled in software.
    // Linia resetu, sprawdzana programowo.
    int rst;   // -1 = nieuzywany
};

// SpiCaptureStats - capture statistics shown by "status" and the tests.
// SpiCaptureStats - statystyki przechwytywania pokazywane w "status" i testach.
struct SpiCaptureStats {
    // Decoded bytes.
    // Zdekodowane bajty.
    uint32_t bytes;        // zdekodowane bajty
    // Of which commands.
    // W tym komendy.
    uint32_t commands;     // z tego komendy (D/C = 0)
    // PIO restarts after a torn byte.
    // Restarty PIO po urwanym bajcie.
    uint32_t smRestarts;   // restarty PIO po urwanym bajcie (CS w gore w srodku bajtu)
    // RST edges.
    // Zbocza RST.
    uint32_t resets;       // zbocza na RST
    // DMA overtook the decoder - data lost (must stay 0).
    // DMA wyprzedzilo dekoder - utrata danych (musi byc 0).
    uint32_t overruns;     // DMA okrazylo dekoder (utrata danych)
    // Peak backlog of undecoded bytes.
    // Najwieksza kolejka niezdekodowanych bajtow.
    uint32_t maxPending;   // najwiecej bajtow czekajacych na dekodowanie
    // DMA channel re-arms.
    // Ponowne uzbrojenia kanalu DMA.
    uint32_t dmaRearms;    // ponowne uzbrojenia kanalu DMA (licznik transferow sie skonczyl)
    // PIO waited for FIFO space (DMA too slow).
    // PIO czekalo na miejsce w FIFO (DMA nie nadazalo).
    uint32_t rxStalls;     // PIO czekalo na miejsce w FIFO (DMA nie nadazalo) - gubi wtedy zbocza SCK
    // Core 1 decoding load in the last second.
    // Obciazenie rdzenia 1 dekodowaniem w ostatniej sekundzie.
    uint32_t loadPct;      // obciazenie rdzenia 1 dekodowaniem w ostatniej sekundzie
    // Peak one-second load.
    // Najwieksze obciazenie w jednej sekundzie.
    uint32_t peakLoadPct;  // najwieksze obciazenie w jednej sekundzie
    // Peak decoded KB/s.
    // Najwiecej zdekodowanych KB/s.
    uint32_t peakKBps;     // najwiecej zdekodowanych KB/s w jednej sekundzie
    // PIO restarts by program position (diagnostics).
    // Restarty PIO wg miejsca w programie (diagnostyka).
    uint32_t restartAt[25];  // restarty PIO wg miejsca w programie (0 = czeka na CS, 1+3k.. = bit 7-k)
};

// SpiCapture - abstract SPI capture; each chip has its own implementation (RP2350: PioSpiCapture).
// SpiCapture - abstrakcyjne przechwytywanie SPI; kazdy uklad ma wlasna implementacje (RP2350: PioSpiCapture).
// Interfejs przechwytywania SPI. Kazdy uklad ma wlasna implementacje (RP2350: PIO + DMA).
class SpiCapture {
public:
    // Virtual destructor.
    // Wirtualny destruktor.
    virtual ~SpiCapture() = default;
    // Starts the capture on the given pins, results go to sink.
    // Startuje przechwytywanie na podanych pinach, wyniki ida do sink.
    virtual bool begin(const SpiPins& pins, SpiSink* sink) = 0;
    // Decodes everything captured so far (core 1 loop).
    // Dekoduje wszystko, co juz przechwycono (petla rdzenia 1).
    // Wywolywane w petli rdzenia 1: dekoduje wszystko, co DMA zdazylo zapisac.
    virtual void poll() = 0;
    // Current statistics.
    // Biezace statystyki.
    virtual SpiCaptureStats stats() const = 0;
};
