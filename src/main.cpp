// VirtualLcd HDMI na Adafruit Feather RP2350 with HSTX - plytka udaje wyswietlacz SPI,
// obraz wychodzi zlaczem HSTX (adapter 22-pin FPC -> DVI/HDMI) na monitor/TV.
//
// Rdzen 0: przerwanie linii HDMI, konsola USB, testy.  Rdzen 1: tylko przechwytywanie i dekodowanie SPI.
// Zegar ustawia biblioteka Adafruit DVI HSTX (240 MHz, 1,15 V) - patrz doc/projektHdmi.md.

#include <Arduino.h>

#include "Settings.h"
#include "VirtualLcd.h"
#include "console/SerialConsole.h"
#include "hdmi/HdmiOutput.h"

// Emulator input pins (Feather: A0-A3, D24).
// Piny wejsciowe emulatora (Feather: A0-A3, D24).
// Polaczenie z mikrokontrolerem, na ktorym dziala program z LCD (+ wspolna masa).
// MOSI, D/C, SCK, CS musza byc kolejnymi GPIO - tak czyta je PIO. Na Featherze jedyny wolny ciag
// czterech kolejnych pinow to A0-A3 (GPIO2/3 ida na zlacze HSTX).
static constexpr SpiPins kPins = {
    .mosi = 26,  // A0
    .dc = 27,    // A1
    .sck = 28,   // A2
    .cs = 29,    // A3
    .rst = 24,   // D24
};

// Display LED pin, odd GPIO.
// Pin LED wyswietlacza, nieparzysty GPIO.
// Pin LED (podswietlenie) wyswietlacza - musi byc nieparzystym GPIO (kanal B licznika PWM).
static constexpr int kBacklightPin = 25;  // D25

// Self-test sender pins (SPI1).
// Piny nadajnika autotestu (SPI1).
// Nadajnik testow (test petli i demo, sprzetowe SPI1). Polaczyc przewodami z pinami powyzej:
// D10->A2 (SCK), D11->A0 (MOSI), D9->A1 (D/C), D6->A3 (CS), D5->D24 (RST).
// Mikrokontroler z programem musi byc wtedy odlaczony. Testy uruchamia sie z konsoli USB.
// GPIO10/11 sa tez na zlaczu HSTX - jesli adapter DVI ich uzywa, przeniesc na SPI0 (SCK 22, MOSI 23).
static constexpr LoopbackPins kLoopbackPins = {
    .sck = 10,
    .mosi = 11,
    .dc = 9,
    .cs = 6,
    .rst = 5,
};

// The emulator.
// Emulator.
static VirtualLcd s_lcd;
// USB console.
// Konsola USB.
static SerialConsole s_console;
// Current LCD settings (loaded from flash).
// Biezace ustawienia LCD (wczytane z flasha).
static LcdSettings s_lcdSettings;
// Current HDMI settings.
// Biezace ustawienia HDMI.
static HdmiSettings s_hdmiSettings;
// Core 0 finished setup() - core 1 may start capture.
// Rdzen 0 skonczyl setup() - rdzen 1 moze startowac przechwytywanie.
static volatile bool s_core0Ready = false;

// Core 0 start: settings, HDMI object (before capture!), emulator, boot screen, HDMI, console.
// Start rdzenia 0: ustawienia, obiekt HDMI (przed przechwytywaniem!), emulator, ekran startowy, HDMI, konsola.
void setup() {
    Serial.begin(115200);
    uint32_t start = millis();
    while (!Serial && millis() - start < 2000) delay(10);  // chwila na otwarcie monitora USB

    bool saved = Settings::loadLcd(s_lcdSettings);
    saved = Settings::loadHdmi(s_hdmiSettings) && saved;
    Serial.println(saved ? "[main] Ustawienia odczytane z flasha" : "[main] Brak zapisanych ustawien - domyslne (\"config\")");

    // Obiekt HDMI przed przechwytywaniem SPI: biblioteka zajmuje kanaly DMA 0-2.
    if (!HdmiOutput::create(s_hdmiSettings.mode)) Serial.println("[main] Brak pamieci na HDMI");

    VirtualLcdConfig config = {};
    config.pins = kPins;
    config.driver = s_lcdSettings.driver;
    config.resolution = s_lcdSettings.resolution;
    config.backlightPin = kBacklightPin;
    config.ignoreBacklight = s_lcdSettings.ignoreBacklight;
    config.loopbackPins = kLoopbackPins;
    if (!s_lcd.beginCore0(config)) Serial.println("[main] Start VirtualLcd nie powiodl sie");

    HdmiOutput::setRotation(s_lcdSettings.rotation);
    HdmiOutput::setScale(s_lcdSettings.scale);
    HdmiOutput::setBorder(s_hdmiSettings.border);
    HdmiOutput::setAspect(s_hdmiSettings.aspect);
    HdmiOutput::setZoom(s_hdmiSettings.zoom);
    // Ekran startowy z ustawieniami - do pierwszych danych SPI.
    SerialConsole::buildSplash(s_lcdSettings, s_hdmiSettings, saved);
    HdmiOutput::setWaiting(true);
    if (HdmiOutput::begin(s_lcd))
        Serial.printf("[main] HDMI %ux480, zegar %lu MHz\n", HdmiOutput::width(),
                      (unsigned long)(rp2040.f_cpu() / 1000000));
    else
        Serial.println("[main] HDMI nie wystartowalo");

    // During tests (loopback, demo) core 0 is busy sending - keep the console and HDMI updated meanwhile
    // (HdmiOutput::poll ends the boot screen and follows the controller change made by the test).
    // W czasie testow (petla, demo) rdzen 0 jest zajety nadawaniem - konsola i HDMI dzialaja dalej
    // (HdmiOutput::poll zdejmuje ekran startowy i nadaza za zmiana sterownika zrobiona przez test).
    SpiLcdMaster::setIdleHook(
        [](void*) {
            HdmiOutput::poll();
            s_console.poll();
        },
        nullptr);
    SerialConsole::printConfig(s_lcdSettings, s_hdmiSettings);
    s_console.begin(s_lcd, s_lcdSettings, s_hdmiSettings);
    s_core0Ready = true;
}

// Core 0 loop: emulator tasks, HDMI geometry, console.
// Petla rdzenia 0: zadania emulatora, geometria HDMI, konsola.
void loop() {
    s_lcd.loopCore0();
    HdmiOutput::poll();
    s_console.poll();
}

// Core 1 start: waits for core 0, then starts SPI capture.
// Start rdzenia 1: czeka na rdzen 0, potem startuje przechwytywanie SPI.
void setup1() {
    while (!s_core0Ready) delay(1);
    if (!s_lcd.beginCore1()) Serial.println("[main] Przechwytywanie SPI nie wystartowalo");
}

// Core 1 loop: SPI decoding only.
// Petla rdzenia 1: tylko dekodowanie SPI.
void loop1() { s_lcd.loopCore1(); }
