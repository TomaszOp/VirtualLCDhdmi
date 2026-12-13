#pragma once

#include <stddef.h>
#include <stdint.h>

#include <atomic>

#include "pico/critical_section.h"

// TestLog - shared log of the tests and the sender lock (one test at a time). Lines go to the console as [test].
// TestLog - wspolny log testow i blokada nadajnika (jeden test naraz). Linie ida do konsoli jako [test].
// Wspolny log testow uruchamianych ze strony (test petli, demo) i blokada nadajnika SPI:
// naraz moze dzialac tylko jeden test, bo korzystaja z tych samych pinow.
class TestLog {
public:
    // Initialises the lock.
    // Inicjuje blokade.
    TestLog() { critical_section_init(&lock_); }

    // Takes the sender and clears the log. false = another test running.
    // Zajmuje nadajnik i czysci log. false = trwa inny test.
    // Zajmuje nadajnik i czysci log. false = inny test juz trwa.
    bool begin();
    // Releases the sender.
    // Zwalnia nadajnik.
    void end();
    // A test is running.
    // Trwa test.
    bool running() const { return running_; }

    // Adds a printf-style line (no float!) and prints it.
    // Dodaje linie w stylu printf (bez float!) i ja wypisuje.
    void log(const char* fmt, ...) __attribute__((format(printf, 2, 3)));

    // Change counter.
    // Licznik zmian.
    // Numer kolejny zmienia sie po kazdym wpisie i zmianie stanu - serwer WWW wie, kiedy wyslac log.
    uint32_t seq() const { return seq_; }
    // Copies the log text.
    // Kopiuje tekst logu.
    void copy(char* out, size_t len);

private:
    // Protects the text between cores.
    // Chroni tekst miedzy rdzeniami.
    critical_section_t lock_;
    // Log text.
    // Tekst logu.
    char text_[1024] = {};
    // Text length.
    // Dlugosc tekstu.
    size_t len_ = 0;
    // Change counter.
    // Licznik zmian.
    std::atomic<uint32_t> seq_{0};
    // Sender taken.
    // Nadajnik zajety.
    std::atomic<bool> running_{false};
};
