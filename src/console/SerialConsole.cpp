// SerialConsole.cpp - USB console commands and the config wizard.
//
// SerialConsole.cpp - komendy konsoli USB i kreator config.

#include "SerialConsole.h"

#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "Config.h"
#include "Version.h"
#include "VirtualLcd.h"
#include "hdmi/HdmiOutput.h"
#include "lang/Lang.h"

namespace {

// Text of the "help" command.
// Tekst komendy "help".
const char* kHelp = TXT_HELP;

// Program name and version (console greeting, "status").
// Nazwa i wersja programu (powitanie konsoli, "status").
const char* kVersionLine = "Virtual LCD HDMI v" VLCD_VERSION;

// RRGGBB -> RGB565.
// RRGGBB -> RGB565.
uint16_t rgb888to565(uint32_t c) {
    return ((c >> 8) & 0xF800) | ((c >> 5) & 0x07E0) | ((c >> 3) & 0x001F);
}

// RGB565 -> RRGGBB.
// RGB565 -> RRGGBB.
uint32_t rgb565to888(uint16_t c) {
    uint32_t r = (c >> 11) & 0x1F, g = (c >> 5) & 0x3F, b = c & 0x1F;
    return ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
}

// Border colour names in the wizard, in the order of the ConfigWizard colours.
// Nazwy kolorow ramki w kreatorze, w kolejnosci kolorow z ConfigWizard.
const char* const kBorderNames[ConfigWizard::kBorderCount] = {TXT_BORDER_BLACK, TXT_BORDER_DARK_GRAY, TXT_BORDER_GRAY,
                                                              TXT_BORDER_WHITE, TXT_BORDER_NAVY};

// Last "saved" argument of buildSplash (for rebuildSplash).
// Ostatni argument "saved" z buildSplash (dla rebuildSplash).
bool s_splashSaved = true;

// Parses a number 1..count, 0 = invalid.
// Parsuje numer 1..count, 0 = niepoprawny.
// Numer z listy 1..count; 0 = niepoprawny.
int parseChoice(const char* in, int count) {
    char* end;
    long v = strtol(in, &end, 10);
    return (*end == 0 && v >= 1 && v <= count) ? (int)v : 0;
}

}  // namespace

void SerialConsole::begin(VirtualLcd& lcd, LcdSettings& lcdSettings, HdmiSettings& hdmiSettings) {
    lcd_ = &lcd;
    lcdSet_ = &lcdSettings;
    hdmiSet_ = &hdmiSettings;
    Serial.println(kVersionLine);
    Serial.println(TXT_CON_WELCOME);
    prompt();
}

void SerialConsole::prompt() { Serial.print(wiz_.active() ? TXT_CON_PROMPT_WIZARD : "> "); }

void SerialConsole::printConfig(const LcdSettings& lcd, const HdmiSettings& hdmi) {
    const PanelSize* p = VirtualLcd::findPanel(lcd.driver, lcd.resolution);
    Serial.println(TXT_CFG_HEADER);
    Serial.printf(TXT_CFG_DRIVER, lcd.driver);
    if (p)
        Serial.printf(TXT_CFG_RESOLUTION, p->name, p->width, p->height, p->x, p->y,
                      p->round ? TXT_CFG_RESOLUTION_ROUND : "");
    Serial.printf(TXT_CFG_ROTATION, lcd.rotation);
    if (lcd.scale)
        Serial.printf(TXT_CFG_SCALE, lcd.scale);
    else
        Serial.println(TXT_CFG_SCALE_FIT);
    Serial.printf(TXT_CFG_BACKLIGHT, lcd.ignoreBacklight ? TXT_CFG_BACKLIGHT_IGNORED : TXT_CFG_BACKLIGHT_PIN);
    Serial.printf(TXT_CFG_HDMI, hdmi.mode);
    Serial.printf(TXT_CFG_ZOOM, hdmi.zoom ? TXT_CFG_ZOOM_ON : TXT_OFF);
    Serial.printf(TXT_CFG_ASPECT, hdmi.aspect ? TXT_CFG_ASPECT_ON : TXT_OFF);
    Serial.printf(TXT_CFG_BORDER, (unsigned long)rgb565to888(hdmi.border));
    Serial.println(TXT_CFG_FOOTER);
}

void SerialConsole::splashSettings(uint8_t row, const LcdSettings& lcd, const HdmiSettings& hdmi) {
    const PanelSize* p = VirtualLcd::findPanel(lcd.driver, lcd.resolution);
    char buf[64];
    snprintf(buf, sizeof(buf), TXT_SPLASH_LCD, lcd.driver, p ? p->name : "", p && p->round ? TXT_SPLASH_ROUND : "");
    HdmiOutput::splashText(row, buf, 0x07FF);
    if (lcd.scale)
        snprintf(buf, sizeof(buf), TXT_SPLASH_ROT_SCALE, lcd.rotation, lcd.scale);
    else
        snprintf(buf, sizeof(buf), TXT_SPLASH_ROT_FIT, lcd.rotation);
    HdmiOutput::splashText(row + 1, buf, 0x07FF);
    snprintf(buf, sizeof(buf), TXT_SPLASH_HDMI, hdmi.mode, hdmi.zoom ? " X1.33" : "",
             hdmi.aspect ? " 16:9" : "",
             lcd.ignoreBacklight ? TXT_SPLASH_LED_IGNORED : TXT_SPLASH_LED_MEASURED);
    HdmiOutput::splashText(row + 2, buf, 0x07FF);
}

void SerialConsole::buildSplash(const LcdSettings& lcd, const HdmiSettings& hdmi, bool saved) {
    s_splashSaved = saved;
    HdmiOutput::splashClear();
    HdmiOutput::splashText(0, TXT_SPLASH_TITLE, 0xFFFF, 2, true);
    HdmiOutput::splashText(2, TXT_SPLASH_SUBTITLE " - V" VLCD_VERSION, 0x8410, 1, true);
    splashSettings(3, lcd, hdmi);
    HdmiOutput::splashText(7, TXT_SPLASH_WAITING, 0xFFE0, 2, true);
#if VLCD_BUTTONS
    HdmiOutput::splashText(9, TXT_MENU_OPEN_HINT, 0x8410, 1, true);
#endif
    // GPIO numbers from Config.h; the LED only when it is used.
    // Numery GPIO z Config.h; LED tylko wtedy, gdy jest uzywany.
    char buf[64];
    int len = snprintf(buf, sizeof(buf), TXT_SPLASH_PINS, Config::kPinMosi, Config::kPinDc, Config::kPinSck,
                       Config::kPinCs, Config::kPinRst);
    if (Config::kPinBacklight >= 0 && len > 0 && len < (int)sizeof(buf))
        snprintf(buf + len, sizeof(buf) - len, TXT_SPLASH_PIN_LED, Config::kPinBacklight);
    HdmiOutput::splashText(10, buf, 0x8410, 1, true);
    if (!saved) HdmiOutput::splashText(11, TXT_SPLASH_NOT_SAVED, 0xFB00, 1, true);
    // Row 12 stays empty: the repository address is set apart from the settings.
    // Wiersz 12 zostaje pusty: adres repozytorium jest odsuniety od ustawien.
    HdmiOutput::splashText(13, VLCD_REPO_URL, 0x8410, 1, true);
}

void SerialConsole::rebuildSplash(const LcdSettings& lcd, const HdmiSettings& hdmi) {
    buildSplash(lcd, hdmi, s_splashSaved);
}

void SerialConsole::markSplashSaved() { s_splashSaved = true; }

void SerialConsole::wizardStart() {
    wiz_.start(*lcdSet_, *hdmiSet_);
    Serial.println(TXT_WIZ_START);
    wizardAsk();
}

void SerialConsole::abortWizard() {
    if (!wiz_.active()) return;
    wiz_.stop();
    len_ = 0;
    Serial.print("\r\n");
    Serial.println(TXT_WIZ_ABORTED);
    prompt();
}

void SerialConsole::wizardAsk() {
    const int cur = wiz_.currentOption();
    auto now = [cur](int i) { return i == cur ? TXT_NOW : ""; };
    switch (wiz_.step()) {
        case ConfigWizard::Driver:
            Serial.println(TXT_WIZ_DRIVER);
            for (int i = 0; i < wiz_.optionCount(); i++)
                Serial.printf("  %d) %s%s\n", i + 1, VirtualLcd::driverName(i), now(i));
            break;
        case ConfigWizard::Resolution:
            Serial.printf(TXT_WIZ_RESOLUTION, VirtualLcd::driverName(wiz_.driverIndex()));
            for (int i = 0; i < wiz_.optionCount(); i++) {
                const PanelSize& p = VirtualLcd::panel(wiz_.driverIndex(), i);
                Serial.printf("  %d) %s%s%s\n", i + 1, p.name, p.round ? TXT_ROUND_SUFFIX : "", now(i));
            }
            break;
        case ConfigWizard::Rotation:
            Serial.println(TXT_WIZ_ROTATION);
            for (int i = 0; i < wiz_.optionCount(); i++)
                Serial.printf("  %d) %u%s\n", i + 1, ConfigWizard::rotation(i), now(i));
            break;
        case ConfigWizard::Scale:
            Serial.println(TXT_WIZ_SCALE);
            Serial.printf(TXT_WIZ_SCALE_FIT, now(0));
            for (int i = 1; i < wiz_.optionCount(); i++) Serial.printf("  %d) %dx%s\n", i + 1, i, now(i));
            break;
        case ConfigWizard::Backlight:
            Serial.println(TXT_WIZ_BACKLIGHT);
            Serial.printf(TXT_WIZ_BACKLIGHT_IGNORE, now(0));
            Serial.printf(TXT_WIZ_BACKLIGHT_MEASURE, now(1));
            break;
        case ConfigWizard::Mode:
            Serial.println(TXT_WIZ_MODE);
            Serial.printf("  1) 640x480%s\n", now(0));
            Serial.printf("  2) 720x480%s\n", now(1));
            break;
        case ConfigWizard::Zoom:
            Serial.println(TXT_WIZ_ZOOM);
            Serial.printf(TXT_WIZ_ZOOM_NO, now(0));
            Serial.printf(TXT_WIZ_ZOOM_YES, now(1));
            break;
        case ConfigWizard::Aspect:
            Serial.println(TXT_WIZ_ASPECT);
            Serial.printf(TXT_WIZ_ASPECT_NO, now(0));
            Serial.printf(TXT_WIZ_ASPECT_YES, now(1));
            break;
        case ConfigWizard::Border:
            Serial.println(TXT_WIZ_BORDER);
            for (int i = 0; i < wiz_.optionCount(); i++)
                Serial.printf("  %d) %s%s\n", i + 1, kBorderNames[i], now(i));
            break;
        case ConfigWizard::Finish:
            Serial.println();
            printConfig(wiz_.lcd(), wiz_.hdmi());
            Serial.println(TXT_WIZ_SAVE_APPLY);
            Serial.println(TXT_WIZ_APPLY_ONLY);
            Serial.println(TXT_WIZ_CANCEL);
            break;
        default:
            break;
    }
}

void SerialConsole::wizardInput(const char* in) {
    if (!strcasecmp(in, "q")) {
        wiz_.stop();
        Serial.println(TXT_WIZ_ABORTED);
        return;
    }
    const int n = parseChoice(in, wiz_.optionCount());
    if (wiz_.step() == ConfigWizard::Finish) {
        if (n == 3) {
            wiz_.stop();
            Serial.println(TXT_WIZ_CANCELLED);
        } else if (n) {
            wizardApply(n == 1);
        } else {
            Serial.println(TXT_WIZ_INVALID);
        }
        return;
    }
    if (in[0] == 0) {
        wiz_.keep();
    } else if (n) {
        wiz_.choose(n - 1);
    } else if (wiz_.step() == ConfigWizard::Border && strlen(in) == 6 &&
               strspn(in, "0123456789abcdefABCDEF") == 6) {
        wiz_.chooseBorder(rgb888to565(strtoul(in, nullptr, 16)));
    } else {
        Serial.println(TXT_WIZ_INVALID);
        return;
    }
    wizardAsk();
}

void SerialConsole::wizardApply(bool save) {
    const ConfigWizard::Result r = wiz_.apply(*lcd_, *lcdSet_, *hdmiSet_, save);
    if (!r.driverOk) Serial.println(TXT_WIZ_DRIVER_ERROR);
    Serial.printf(TXT_WIZ_APPLIED, HdmiOutput::activeScale(),
                  hdmiSet_->zoom && !HdmiOutput::activeZoom() ? TXT_WIZ_ZOOM_SKIPPED : "");
    if (HdmiOutput::waiting()) buildSplash(*lcdSet_, *hdmiSet_, true);
    if (save) Serial.println(r.saveOk ? TXT_WIZ_SAVED : TXT_WIZ_SAVE_ERROR);
    if (r.modeChanged) Serial.println(save ? TXT_WIZ_MODE_AFTER_REBOOT : TXT_WIZ_MODE_NEEDS_SAVE);
}

void SerialConsole::poll() {
    // Monitor portu (pio device monitor) nie pokazuje wpisywanych znakow - konsola odsyla je sama (echo).
    while (Serial.available()) {
        int c = Serial.read();
        if (c == '\r' || c == '\n') {
            // Pusty Enter: LF po CR pomijany. W kreatorze pusty Enter = "bez zmian".
            if (len_ || c == '\r') {
                line_[len_] = 0;
                Serial.print("\r\n");
                if (wiz_.active())
                    wizardInput(line_);
                else if (len_)
                    execute(line_);
                len_ = 0;
                prompt();
            }
        } else if (c == 8 || c == 127) {  // Backspace / Delete
            if (len_) {
                len_--;
                Serial.print("\b \b");
            }
        } else if (c >= 32 && c < 127 && len_ < sizeof(line_) - 1) {
            line_[len_++] = (char)c;
            Serial.write((char)c);
        }
    }
    // Log testow wypisuje sam TestLog::log() z przedrostkiem [test] - tu juz nie (bylo podwojnie).
}

void SerialConsole::execute(char* line) {
    char* argv[5] = {};
    int argc = 0;
    for (char* tok = strtok(line, " \t"); tok && argc < 5; tok = strtok(nullptr, " \t")) argv[argc++] = tok;
    if (!argc) return;
    const char* cmd = argv[0];

    if (!strcasecmp(cmd, "config")) {
        wizardStart();
    } else if (!strcasecmp(cmd, "show")) {
        printConfig(*lcdSet_, *hdmiSet_);
    } else if (!strcasecmp(cmd, "help") || !strcmp(cmd, "?")) {
        Serial.print(kHelp);
    } else if (!strcasecmp(cmd, "status")) {
        printStatus();
    } else if (!strcasecmp(cmd, "drivers")) {
        printDrivers();
    } else if (!strcasecmp(cmd, "driver") && argc >= 2) {
        const char* res = argc >= 3 ? argv[2] : "";
        if (lcd_->selectDriver(argv[1], res)) {
            VirtualLcdStatus st = lcd_->status();
            strncpy(lcdSet_->driver, st.driver, sizeof(lcdSet_->driver) - 1);
            strncpy(lcdSet_->resolution, st.resolution, sizeof(lcdSet_->resolution) - 1);
            Serial.printf("OK: %s %s\n", st.driver, st.resolution);
        } else {
            Serial.println(TXT_CMD_DRIVER_UNKNOWN);
        }
    } else if (!strcasecmp(cmd, "rot") && argc >= 2) {
        lcdSet_->rotation = atoi(argv[1]);
        HdmiOutput::setRotation(lcdSet_->rotation);
        HdmiOutput::poll();
        Serial.printf(TXT_CMD_SCALE_NOW "\n", HdmiOutput::activeScale());
    } else if (!strcasecmp(cmd, "scale") && argc >= 2) {
        lcdSet_->scale = atoi(argv[1]);
        HdmiOutput::setScale(lcdSet_->scale);
        HdmiOutput::poll();
        Serial.printf(TXT_CMD_SCALE_NOW, HdmiOutput::activeScale());
        if (lcdSet_->scale > HdmiOutput::activeScale())
            Serial.print(TXT_CMD_SCALE_TOO_BIG);
        Serial.println();
    } else if (!strcasecmp(cmd, "border") && argc >= 2) {
        hdmiSet_->border = rgb888to565(strtoul(argv[1], nullptr, 16));
        HdmiOutput::setBorder(hdmiSet_->border);
        Serial.println("OK");
    } else if (!strcasecmp(cmd, "aspect") && argc >= 2) {
        hdmiSet_->aspect = !strcasecmp(argv[1], "on");
        HdmiOutput::setAspect(hdmiSet_->aspect);
        HdmiOutput::poll();
        Serial.printf(TXT_CMD_ASPECT, hdmiSet_->aspect ? TXT_ON : TXT_OFF,
                      HdmiOutput::activeScale());
    } else if (!strcasecmp(cmd, "zoom") && argc >= 2) {
        hdmiSet_->zoom = !strcasecmp(argv[1], "on");
        HdmiOutput::setZoom(hdmiSet_->zoom);
        HdmiOutput::poll();
        Serial.printf(TXT_CMD_ZOOM, hdmiSet_->zoom ? TXT_ON : TXT_OFF,
                      HdmiOutput::activeScale(),
                      hdmiSet_->zoom && !HdmiOutput::activeZoom() ? TXT_CMD_ZOOM_SKIPPED : "");
    } else if (!strcasecmp(cmd, "backlight") && argc >= 2) {
        lcdSet_->ignoreBacklight = strcasecmp(argv[1], "on") != 0;
        lcd_->setBacklightIgnored(lcdSet_->ignoreBacklight);
        Serial.println(TXT_CMD_BACKLIGHT);
    } else if (!strcasecmp(cmd, "mode") && argc >= 2) {
        hdmiSet_->mode = atoi(argv[1]) == 720 ? 720 : 640;
        Serial.printf(TXT_CMD_MODE, hdmiSet_->mode);
    } else if (!strcasecmp(cmd, "save")) {
        bool ok = Settings::saveLcd(*lcdSet_) && Settings::saveHdmi(*hdmiSet_);
        Serial.println(ok ? TXT_CMD_SAVED : TXT_CMD_SAVE_ERROR);
    } else if (!strcasecmp(cmd, "pattern")) {
        HdmiOutput::setWaiting(false);
        lcd_->runTestPattern();
        Serial.println("OK");
    } else if (!strcasecmp(cmd, "test")) {
        const char* what = argc >= 2 ? argv[1] : lcdSet_->driver;
        Serial.println(lcd_->loopback().start(what) ? TXT_CMD_TEST_START : TXT_CMD_TEST_BUSY);
    } else if (!strcasecmp(cmd, "demo")) {
        const char* drv = argc >= 2 ? argv[1] : lcdSet_->driver;
        const char* res = argc >= 3 ? argv[2] : (argc >= 2 ? "" : lcdSet_->resolution);
        uint32_t mhz = argc >= 4 ? atoi(argv[3]) : 20;
        Serial.println(lcd_->demo().start(drv, res, mhz) ? TXT_CMD_DEMO_START : TXT_CMD_DEMO_ERROR);
    } else if (!strcasecmp(cmd, "reboot")) {
        Serial.flush();
        rp2040.reboot();
    } else {
        Serial.println(TXT_CMD_UNKNOWN);
    }
}

void SerialConsole::printDrivers() {
    for (size_t i = 0; i < VirtualLcd::driverCount(); i++) {
        Serial.printf("%-10s", VirtualLcd::driverName(i));
        for (size_t j = 0; j < VirtualLcd::panelCount(i); j++) Serial.printf(" %s", VirtualLcd::panel(i, j).name);
        Serial.println();
    }
}

void SerialConsole::printStatus() {
    Serial.println(kVersionLine);
    VirtualLcdStatus s = lcd_->status();
    Serial.printf(TXT_STATUS_LCD, s.driver, s.resolution, s.width,
                  s.height, s.offsetX, s.offsetY, s.round ? TXT_STATUS_ROUND : "", s.displayOn, s.inverted,
                  (unsigned long)s.commands);
    Serial.printf(TXT_STATUS_LED, s.backlight, s.backlightMeasured,
                  s.backlightIgnored ? TXT_STATUS_LED_IGNORED : "");
    const SpiCaptureStats& c = s.capture;
    Serial.printf(TXT_STATUS_SPI,
                  (unsigned long)c.bytes, (unsigned long)c.commands, (unsigned long)c.overruns,
                  (unsigned long)c.rxStalls, (unsigned long)c.smRestarts, (unsigned long)c.loadPct,
                  (unsigned long)c.peakLoadPct, (unsigned long)c.peakKBps);
    Serial.printf(TXT_STATUS_HDMI,
                  HdmiOutput::width(), HdmiOutput::height(), (unsigned long)HdmiOutput::frameCount(),
                  HdmiOutput::activeScale(), lcdSet_->rotation, (unsigned long)HdmiOutput::takeMaxLineUs());
    Serial.printf(TXT_STATUS_CLOCK, (unsigned long)(rp2040.f_cpu() / 1000000),
                  rp2040.getFreeHeap());
}
