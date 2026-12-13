#pragma once

#include "SpiCapture.h"
#include "hardware/pio.h"

// PioSpiCapture - RP2350 SPI capture: PIO samples MOSI + D/C on SCK edges, DMA copies words into
// a 32 KB ring in SRAM, poll() on core 1 turns them into bytes and commands for the controller.
// PioSpiCapture - przechwytywanie SPI na RP2350: PIO probkuje MOSI + D/C na zboczach SCK, DMA kopiuje slowa
// do pierscienia 32 KB w SRAM, poll() na rdzeniu 1 zamienia je na bajty i komendy dla sterownika.
// Przechwytywanie SPI na RP2350: PIO sklada bity (MOSI + D/C na kazde zbocze SCK),
// DMA przepisuje slowa 16-bit (1 slowo = 1 bajt SPI) do pierscienia w SRAM,
// rdzen 1 zamienia je na bajty i komendy dla sterownika LCD.
class PioSpiCapture : public SpiCapture {
public:
    // Configures pins, loads the PIO program, claims a DMA channel and starts it.
    // Ustawia piny, laduje program PIO, zajmuje kanal DMA i go uruchamia.
    bool begin(const SpiPins& pins, SpiSink* sink) override;
    // Decodes the ring (RAM): data bytes in chunks, commands, RST, PIO restarts, statistics.
    // Dekoduje pierscien (RAM): bajty danych porcjami, komendy, RST, restarty PIO, statystyki.
    void poll() override;
    // Statistics copy.
    // Kopia statystyk.
    SpiCaptureStats stats() const override { return stats_; }

private:
    // Ring size as a power of two (32 KB).
    // Rozmiar pierscienia jako potega 2 (32 KB).
    static constexpr uint32_t kRingBits = 15;                // pierscien 32 KB (wymog DMA: potega 2, wyrownany)
    // Ring size in 16-bit words.
    // Rozmiar pierscienia w slowach 16-bit.
    static constexpr uint32_t kRingWords = (1u << kRingBits) / 2;
    // DMA transfer count per arming.
    // Liczba transferow DMA na jedno uzbrojenie.
    static constexpr uint32_t kMaxTransfers = 0x0FFFFFFF;    // licznik transferow DMA w jednym uzbrojeniu
    // Size of the data chunk passed to onData().
    // Rozmiar porcji danych przekazywanej do onData().
    static constexpr size_t kDataChunk = 2048;

    // (Re)starts the DMA channel.
    // (Ponownie) uruchamia kanal DMA.
    void armDma();
    // Total number of words written by DMA.
    // Laczna liczba slow zapisanych przez DMA.
    uint64_t dmaTotal() const;  // ile slow DMA zapisalo od startu
    // Passes collected data bytes to the sink.
    // Przekazuje zebrane bajty danych odbiorcy.
    void flushData();

    // Input pins.
    // Piny wejsciowe.
    SpiPins pins_ = {};
    // Receiver (VirtualLcd).
    // Odbiorca (VirtualLcd).
    SpiSink* sink_ = nullptr;
    // PIO block used.
    // Uzywany blok PIO.
    PIO pio_ = nullptr;
    // PIO state machine.
    // Maszyna stanow PIO.
    uint sm_ = 0;
    // Program offset in PIO memory.
    // Polozenie programu w pamieci PIO.
    uint offset_ = 0;
    // DMA channel.
    // Kanal DMA.
    int dmaChannel_ = -1;
    // Words from previous DMA armings.
    // Slowa z poprzednich uzbrojen DMA.
    uint64_t dmaBase_ = 0;  // slowa z poprzednich uzbrojen DMA
    // Words already decoded.
    // Slowa juz zdekodowane.
    uint64_t readTotal_ = 0;
    // Previous RST level (edge detection).
    // Poprzedni stan RST (wykrywanie zbocza).
    bool lastRst_ = true;
    // Counter for the torn-byte check.
    // Licznik do wykrywania urwanego bajtu.
    uint8_t csStuck_ = 0;
    // Decoding time in the current 1 s window.
    // Czas dekodowania w biezacym oknie 1 s.
    uint32_t busyUs_ = 0;       // czas dekodowania w biezacym oknie 1 s
    // Start of the statistics window.
    // Poczatek okna statystyk.
    uint32_t windowStart_ = 0;
    // Bytes in the statistics window.
    // Bajty w oknie statystyk.
    uint32_t windowBytes_ = 0;

    // Buffer of data bytes.
    // Bufor bajtow danych.
    uint8_t data_[kDataChunk];
    // Bytes in data_.
    // Liczba bajtow w data_.
    size_t dataLen_ = 0;
    // Statistics.
    // Statystyki.
    SpiCaptureStats stats_ = {};
};
