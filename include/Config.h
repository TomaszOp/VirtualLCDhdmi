#pragma once

// Config.h - build settings of the program: language, buttons, pins. Rebuild after a change.
// Config.h - ustawienia kompilacji programu: jezyk, przyciski, piny. Po zmianie skompilowac ponownie.
//
// Settings of the emulated LCD and the image (controller, rotation, scale...) are not here: they are changed
// in the console ("config") or in the button menu and stored in flash.
// Ustawien emulowanego LCD i obrazu (sterownik, obrot, skala...) tu nie ma: zmienia sie je w konsoli
// ("config") albo w menu na przyciskach i zapisuje we flashu.

// ---- Language / Jezyk ----
// Console messages and on-screen texts: VLCD_LANG_PL, VLCD_LANG_EN, VLCD_LANG_DE, VLCD_LANG_FR,
// VLCD_LANG_ES, VLCD_LANG_CS or VLCD_LANG_RU (texts in src/lang/).
// Komunikaty konsoli i napisy na ekranie: VLCD_LANG_PL, VLCD_LANG_EN, VLCD_LANG_DE, VLCD_LANG_FR,
// VLCD_LANG_ES, VLCD_LANG_CS albo VLCD_LANG_RU (teksty w src/lang/).
#define VLCD_LANGUAGE VLCD_LANG_EN

// ---- Settings menu on buttons / Menu ustawien na przyciskach ----
// 1 = on, 0 = off (the menu is not compiled and the button pins stay free).
// 1 = wlaczone, 0 = wylaczone (menu nie jest kompilowane, a piny przyciskow zostaja wolne).
#define VLCD_BUTTONS 1

namespace Config {

// Button pins: any free GPIO. Each button connects its pin to GND, no resistors (internal pull-up).
// Piny przyciskow: dowolne wolne GPIO. Kazdy przycisk zwiera swoj pin do GND, bez rezystorow
// (wewnetrzne podciaganie).
constexpr int kButtonUp = 20;    // UP   / GORA (Feather: MI)
constexpr int kButtonDown = 22;  // DOWN / DOL  (Feather: SCK)
constexpr int kButtonOk = 23;    // OK          (Feather: MO)

// ---- Emulator input pins / Piny wejsciowe emulatora ----
// Connected to the microcontroller that runs the LCD program (+ common GND).
// MOSI, D/C, SCK, CS must be consecutive GPIOs - the PIO reads them as a group. On the Feather the only free
// run of four consecutive pins is A0-A3 (GPIO2/3 go to the HSTX connector).
// Polaczenie z mikrokontrolerem, na ktorym dziala program z LCD (+ wspolna masa).
// MOSI, D/C, SCK, CS musza byc kolejnymi GPIO - tak czyta je PIO. Na Featherze jedyny wolny ciag
// czterech kolejnych pinow to A0-A3 (GPIO2/3 ida na zlacze HSTX).
constexpr int kPinMosi = 26;  // A0
constexpr int kPinDc = 27;    // A1
constexpr int kPinSck = 28;   // A2
constexpr int kPinCs = 29;    // A3
constexpr int kPinRst = 24;   // D24

// Display LED (backlight) pin - must be an odd GPIO (channel B of the PWM counter), -1 = none.
// Pin LED (podswietlenie) wyswietlacza - musi byc nieparzystym GPIO (kanal B licznika PWM), -1 = brak.
constexpr int kPinBacklight = 25;  // D25

// ---- Self-test sender pins (hardware SPI1) / Piny nadajnika autotestu (sprzetowe SPI1) ----
// For the loopback test and the demo, started from the console. Wires to the pins above:
// D10->A2 (SCK), D11->A0 (MOSI), D9->A1 (D/C), D6->A3 (CS), D5->D24 (RST); disconnect the other
// microcontroller first. GPIO10/11 are also on the HSTX connector - if the DVI adapter uses them, move the
// sender to SPI0 (SCK 22, MOSI 23) and the buttons to other pins. kTestSck = -1: sender off.
// Do testu petli i dema, uruchamianych z konsoli. Przewody do pinow powyzej:
// D10->A2 (SCK), D11->A0 (MOSI), D9->A1 (D/C), D6->A3 (CS), D5->D24 (RST); mikrokontroler z programem
// musi byc wtedy odlaczony. GPIO10/11 sa tez na zlaczu HSTX - jesli adapter DVI ich uzywa, przeniesc
// nadajnik na SPI0 (SCK 22, MOSI 23), a przyciski na inne piny. kTestSck = -1: nadajnik wylaczony.
constexpr int kTestSck = 10;
constexpr int kTestMosi = 11;
constexpr int kTestDc = 9;
constexpr int kTestCs = 6;
constexpr int kTestRst = 5;

}  // namespace Config
