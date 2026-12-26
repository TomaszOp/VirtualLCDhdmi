// VirtualLcd HDMI na Adafruit Feather RP2350 with HSTX - plytka udaje wyswietlacz SPI,
// obraz wychodzi zlaczem HSTX (adapter 22-pin FPC -> DVI/HDMI) na monitor/TV.
//
// Rdzen 0: przerwanie linii HDMI, konsola USB, testy.  Rdzen 1: tylko przechwytywanie i dekodowanie SPI.
// Zegar ustawia biblioteka Adafruit DVI HSTX (240 MHz, 1,15 V) - patrz doc/projektHdmi.md.

#include <Arduino.h>

#include "Config.h"
#include "PinCheck.h"
#include "Settings.h"
#include "VirtualLcd.h"
#include "console/SerialConsole.h"
#include "hdmi/HdmiOutput.h"
#include "lang/Lang.h"
#if VLCD_BUTTONS
#include "menu/ButtonMenu.h"
#endif

// Pins from include/Config.h (checked by PinCheck.h).
// Piny z include/Config.h (sprawdza je PinCheck.h).
static constexpr SpiPins kPins = {
    .mosi = Config::kPinMosi,
    .dc = Config::kPinDc,
    .sck = Config::kPinSck,
    .cs = Config::kPinCs,
    .rst = Config::kPinRst,
};

// Self-test sender pins.
// Piny nadajnika autotestu.
static constexpr LoopbackPins kLoopbackPins = {
    .sck = Config::kTestSck,
    .mosi = Config::kTestMosi,
    .dc = Config::kTestDc,
    .cs = Config::kTestCs,
    .rst = Config::kTestRst,
};

// The emulator.
// Emulator.
static VirtualLcd s_lcd;
// USB console.
// Konsola USB.
static SerialConsole s_console;
#if VLCD_BUTTONS
// Settings menu on buttons (Config.h: VLCD_BUTTONS).
// Menu ustawien na przyciskach (Config.h: VLCD_BUTTONS).
static ButtonMenu s_menu;
#endif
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
    Serial.println(saved ? TXT_MAIN_SETTINGS_LOADED : TXT_MAIN_SETTINGS_DEFAULT);

    // Obiekt HDMI przed przechwytywaniem SPI: biblioteka zajmuje kanaly DMA 0-2.
    if (!HdmiOutput::create(s_hdmiSettings.mode)) Serial.println(TXT_MAIN_NO_HDMI_MEMORY);

    VirtualLcdConfig config = {};
    config.pins = kPins;
    config.driver = s_lcdSettings.driver;
    config.resolution = s_lcdSettings.resolution;
    config.backlightPin = Config::kPinBacklight;
    config.ignoreBacklight = s_lcdSettings.ignoreBacklight;
    config.loopbackPins = kLoopbackPins;
    if (!s_lcd.beginCore0(config)) Serial.println(TXT_MAIN_VLCD_FAILED);

    HdmiOutput::setRotation(s_lcdSettings.rotation);
    HdmiOutput::setScale(s_lcdSettings.scale);
    HdmiOutput::setBorder(s_hdmiSettings.border);
    HdmiOutput::setAspect(s_hdmiSettings.aspect);
    HdmiOutput::setZoom(s_hdmiSettings.zoom);
    // Ekran startowy z ustawieniami - do pierwszych danych SPI.
    SerialConsole::buildSplash(s_lcdSettings, s_hdmiSettings, saved);
    HdmiOutput::setWaiting(true);
    if (HdmiOutput::begin(s_lcd))
        Serial.printf(TXT_MAIN_HDMI_STARTED, HdmiOutput::width(),
                      (unsigned long)(rp2040.f_cpu() / 1000000));
    else
        Serial.println(TXT_MAIN_HDMI_FAILED);

    // During tests (loopback, demo) core 0 is busy sending - keep the console and HDMI updated meanwhile
    // (HdmiOutput::poll ends the boot screen and follows the controller change made by the test).
    // W czasie testow (petla, demo) rdzen 0 jest zajety nadawaniem - konsola i HDMI dzialaja dalej
    // (HdmiOutput::poll zdejmuje ekran startowy i nadaza za zmiana sterownika zrobiona przez test).
    SpiLcdMaster::setIdleHook(
        [](void*) {
            HdmiOutput::poll();
            s_console.poll();
#if VLCD_BUTTONS
            s_menu.poll();
#endif
        },
        nullptr);
    SerialConsole::printConfig(s_lcdSettings, s_hdmiSettings);
#if VLCD_BUTTONS
    s_menu.begin(s_lcd, s_console, s_lcdSettings, s_hdmiSettings);
#endif
    s_console.begin(s_lcd, s_lcdSettings, s_hdmiSettings);
    s_core0Ready = true;
}

// Core 0 loop: emulator tasks, HDMI geometry, console, button menu.
// Petla rdzenia 0: zadania emulatora, geometria HDMI, konsola, menu na przyciskach.
void loop() {
    s_lcd.loopCore0();
    HdmiOutput::poll();
    s_console.poll();
#if VLCD_BUTTONS
    s_menu.poll();
#endif
}

// Core 1 start: waits for core 0, then starts SPI capture.
// Start rdzenia 1: czeka na rdzen 0, potem startuje przechwytywanie SPI.
void setup1() {
    while (!s_core0Ready) delay(1);
    if (!s_lcd.beginCore1()) Serial.println(TXT_MAIN_CAPTURE_FAILED);
}

// Core 1 loop: SPI decoding only.
// Petla rdzenia 1: tylko dekodowanie SPI.
void loop1() { s_lcd.loopCore1(); }
