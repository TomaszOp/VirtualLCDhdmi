#pragma once

#include <stdint.h>

// Backlight - measures the duty cycle of the display LED (backlight) pin with a PWM slice counter.
// Works for both static levels and PWM; result 0..100 %. Shown in "status".
// Backlight - mierzy wypelnienie sygnalu na pinie LED (podswietlenie) licznikiem plastra PWM.
// Dziala dla stanu stalego i PWM; wynik 0..100 %. Widoczny w "status".
// Emulacja pinu LED (podswietlenie) wyswietlacza: pomiar wypelnienia sygnalu na pinie.
// Stan staly (0/1) i PWM sa mierzone tak samo - licznik PWM RP2350 w trybie "B high"
// liczy takty tylko przy stanie wysokim na pinie (pin musi byc kanalem B plastra PWM, czyli GPIO nieparzyste).
class Backlight {
public:
    // Configures the PWM slice of the pin as a "B high" counter. pin < 0 = disabled. false = invalid pin.
    // Ustawia plaster PWM pinu jako licznik "B high". pin < 0 = wylaczony. false = zly pin.
    bool begin(int pin);
    // Called from the core 0 loop: closes a measurement window every kWindowMs.
    // Wolane w petli rdzenia 0: zamyka okno pomiaru co kWindowMs.
    // Wywolywane w petli rdzenia 0; odczyt co kWindowMs, okna dluzsze niz kMaxWindowUs sa pomijane.
    void poll();
    // Last measured brightness, 0..100 %.
    // Ostatnia zmierzona jasnosc, 0..100 %.
    // Zmierzona jasnosc 0..100 % (ostatnie okno pomiaru).
    uint8_t measured() const { return percent_; }
    // Measured pin, -1 = none.
    // Mierzony pin, -1 = brak.
    int pin() const { return pin_; }

private:
    // Length of one measurement window.
    // Dlugosc jednego okna pomiaru.
    static constexpr uint32_t kWindowMs = 50;
    // Counter clock divider (system clock / 256).
    // Dzielnik zegara licznika (zegar systemowy / 256).
    static constexpr uint32_t kClkDiv = 256;  // takt licznika = zegar systemowy / 256 (16-bit wystarcza na okno)
    // Longer (late) windows are skipped - the 16-bit counter could overflow.
    // Dluzsze (spoznione) okna sa pomijane - 16-bitowy licznik moglby sie przepelnic.
    static constexpr uint32_t kMaxWindowUs = 60000;  // ponizej przepelnienia licznika przy 250 MHz

    // GPIO of the LED pin.
    // GPIO pinu LED.
    int pin_ = -1;
    // PWM slice of the pin.
    // Plaster PWM pinu.
    unsigned slice_ = 0;
    // Start time of the current window (us).
    // Poczatek biezacego okna (us).
    uint32_t windowStartUs_ = 0;
    // Result of the last window.
    // Wynik ostatniego okna.
    uint8_t percent_ = 0;
};
