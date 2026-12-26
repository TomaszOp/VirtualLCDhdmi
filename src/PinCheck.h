#pragma once

#include "Config.h"

// PinCheck.h - checks the pins from include/Config.h at compile time: a wrong pin stops the build with a message.
// PinCheck.h - sprawdza piny z include/Config.h przy kompilacji: zly pin zatrzymuje kompilacje z komunikatem.
namespace PinCheck {

// Pin used by the HSTX block (GPIO12-19) or by parts soldered on the board.
// Pin zajety przez blok HSTX (GPIO12-19) albo elementy wlutowane na plytce.
constexpr bool reserved(int pin) {
#ifdef ARDUINO_ADAFRUIT_FEATHER_RP2350_HSTX
    // 2, 3: HSTX connector, 8: PSRAM, 21: NeoPixel.
    // 2, 3: zlacze HSTX, 8: PSRAM, 21: NeoPixel.
    if (pin == 2 || pin == 3 || pin == 8 || pin == 21) return true;
#endif
    return pin >= 12 && pin <= 19;
}

// Existing GPIO: 0-29 (RP2350A) or 0-47 (RP2350B).
// Istniejacy GPIO: 0-29 (RP2350A) albo 0-47 (RP2350B).
constexpr bool exists(int pin) {
#if defined(PICO_RP2350A) && !PICO_RP2350A
    return pin >= 0 && pin <= 47;
#else
    return pin >= 0 && pin <= 29;
#endif
}

// Pin used by the emulator inputs, the LED or the self-test sender.
// Pin zajety przez wejscia emulatora, LED albo nadajnik autotestu.
constexpr bool used(int pin) {
    using namespace Config;
    if (pin == kPinMosi || pin == kPinDc || pin == kPinSck || pin == kPinCs || pin == kPinRst) return true;
    if (pin == kPinBacklight) return true;
    return kTestSck >= 0 &&
           (pin == kTestSck || pin == kTestMosi || pin == kTestDc || pin == kTestCs || pin == kTestRst);
}

// Pin free for a button.
// Pin wolny dla przycisku.
constexpr bool freeForButton(int pin) { return exists(pin) && !reserved(pin) && !used(pin); }

static_assert(Config::kPinDc == Config::kPinMosi + 1 && Config::kPinSck == Config::kPinMosi + 2 &&
                  Config::kPinCs == Config::kPinMosi + 3,
              "Config.h: kPinMosi, kPinDc, kPinSck, kPinCs musza byc kolejnymi GPIO / must be consecutive GPIOs");
static_assert(Config::kPinBacklight < 0 || Config::kPinBacklight % 2 == 1,
              "Config.h: kPinBacklight musi byc nieparzystym GPIO albo -1 / must be an odd GPIO or -1");

#if VLCD_BUTTONS
static_assert(freeForButton(Config::kButtonUp),
              "Config.h: kButtonUp - pin zajety (SPI, LED, test, HDMI) albo nie istnieje / pin in use or missing");
static_assert(freeForButton(Config::kButtonDown),
              "Config.h: kButtonDown - pin zajety (SPI, LED, test, HDMI) albo nie istnieje / pin in use or missing");
static_assert(freeForButton(Config::kButtonOk),
              "Config.h: kButtonOk - pin zajety (SPI, LED, test, HDMI) albo nie istnieje / pin in use or missing");
static_assert(Config::kButtonUp != Config::kButtonDown && Config::kButtonUp != Config::kButtonOk &&
                  Config::kButtonDown != Config::kButtonOk,
              "Config.h: dwa przyciski maja ten sam pin / two buttons share one pin");
#endif

}  // namespace PinCheck
