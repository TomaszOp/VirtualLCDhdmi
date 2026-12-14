// SerialConsole.cpp - USB console commands and the config wizard.
//
// SerialConsole.cpp - komendy konsoli USB i kreator config.

#include "SerialConsole.h"

#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "VirtualLcd.h"
#include "hdmi/HdmiOutput.h"
#include "lang/Lang.h"

namespace {

// Text of the "help" command.
// Tekst komendy "help".
const char* kHelp = TXT_HELP;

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

// Rotation choices in the wizard.
// Obroty do wyboru w kreatorze.
const uint16_t kRotations[] = {0, 90, 180, 270};

// Border colour choice in the wizard.
// Kolor ramki do wyboru w kreatorze.
struct BorderChoice {
    const char* name;
    uint16_t color;
};
const BorderChoice kBorders[] = {{TXT_BORDER_BLACK, 0x0000}, {TXT_BORDER_DARK_GRAY, 0x2104},
                                 {TXT_BORDER_GRAY, 0x8410},  {TXT_BORDER_WHITE, 0xFFFF},
                                 {TXT_BORDER_NAVY, 0x0010}};

// Registry index of a controller, 0 if unknown.
// Indeks sterownika w rejestrze, 0 gdy nieznany.
int findDriverIndex(const char* name) {
    for (size_t i = 0; i < VirtualLcd::driverCount(); i++)
        if (!strcasecmp(VirtualLcd::driverName(i), name)) return (int)i;
    return 0;
}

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
    Serial.println(TXT_CON_WELCOME);
    prompt();
}

void SerialConsole::prompt() { Serial.print(wiz_ == WizOff ? "> " : TXT_CON_PROMPT_WIZARD); }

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

void SerialConsole::buildSplash(const LcdSettings& lcd, const HdmiSettings& hdmi, bool saved) {
    const PanelSize* p = VirtualLcd::findPanel(lcd.driver, lcd.resolution);
    char buf[64];
    HdmiOutput::splashClear();
    HdmiOutput::splashText(0, TXT_SPLASH_TITLE, 0xFFFF, 2, true);
    HdmiOutput::splashText(2, TXT_SPLASH_SUBTITLE, 0x8410, 1, true);
    snprintf(buf, sizeof(buf), TXT_SPLASH_LCD, lcd.driver, p ? p->name : "", p && p->round ? TXT_SPLASH_ROUND : "");
    HdmiOutput::splashText(3, buf, 0x07FF);
    if (lcd.scale)
        snprintf(buf, sizeof(buf), TXT_SPLASH_ROT_SCALE, lcd.rotation, lcd.scale);
    else
        snprintf(buf, sizeof(buf), TXT_SPLASH_ROT_FIT, lcd.rotation);
    HdmiOutput::splashText(4, buf, 0x07FF);
    snprintf(buf, sizeof(buf), TXT_SPLASH_HDMI, hdmi.mode, hdmi.zoom ? " X1.33" : "",
             hdmi.aspect ? " 16:9" : "",
             lcd.ignoreBacklight ? TXT_SPLASH_LED_IGNORED : TXT_SPLASH_LED_MEASURED);
    HdmiOutput::splashText(5, buf, 0x07FF);
    HdmiOutput::splashText(7, TXT_SPLASH_WAITING, 0xFFE0, 2, true);
    HdmiOutput::splashText(10, TXT_SPLASH_PINS, 0x8410, 1, true);
    if (!saved) HdmiOutput::splashText(11, TXT_SPLASH_NOT_SAVED, 0xFB00, 1, true);
}

void SerialConsole::wizardStart() {
    wizLcd_ = *lcdSet_;
    wizHdmi_ = *hdmiSet_;
    wizDriver_ = findDriverIndex(wizLcd_.driver);
    Serial.println(TXT_WIZ_START);
    wiz_ = WizDriver;
    wizardAsk();
}

void SerialConsole::wizardAsk() {
    switch (wiz_) {
        case WizDriver:
            Serial.println(TXT_WIZ_DRIVER);
            for (size_t i = 0; i < VirtualLcd::driverCount(); i++)
                Serial.printf("  %u) %s%s\n", (unsigned)(i + 1), VirtualLcd::driverName(i),
                              (int)i == wizDriver_ ? TXT_NOW : "");
            break;
        case WizRes: {
            Serial.printf(TXT_WIZ_RESOLUTION, VirtualLcd::driverName(wizDriver_));
            const PanelSize* cur = VirtualLcd::findPanel(wizLcd_.driver, wizLcd_.resolution);
            for (size_t i = 0; i < VirtualLcd::panelCount(wizDriver_); i++) {
                const PanelSize& p = VirtualLcd::panel(wizDriver_, i);
                Serial.printf("  %u) %s%s%s\n", (unsigned)(i + 1), p.name, p.round ? TXT_ROUND_SUFFIX : "",
                              &p == cur ? TXT_NOW : "");
            }
            break;
        }
        case WizRot:
            Serial.println(TXT_WIZ_ROTATION);
            for (size_t i = 0; i < 4; i++)
                Serial.printf("  %u) %u%s\n", (unsigned)(i + 1), kRotations[i],
                              kRotations[i] == wizLcd_.rotation ? TXT_NOW : "");
            break;
        case WizScale:
            Serial.println(TXT_WIZ_SCALE);
            Serial.printf(TXT_WIZ_SCALE_FIT, wizLcd_.scale == 0 ? TXT_NOW : "");
            for (unsigned i = 1; i <= 4; i++)
                Serial.printf("  %u) %ux%s\n", i + 1, i, wizLcd_.scale == i ? TXT_NOW : "");
            break;
        case WizBacklight:
            Serial.println(TXT_WIZ_BACKLIGHT);
            Serial.printf(TXT_WIZ_BACKLIGHT_IGNORE, wizLcd_.ignoreBacklight ? TXT_NOW : "");
            Serial.printf(TXT_WIZ_BACKLIGHT_MEASURE, !wizLcd_.ignoreBacklight ? TXT_NOW : "");
            break;
        case WizMode:
            Serial.println(TXT_WIZ_MODE);
            Serial.printf("  1) 640x480%s\n", wizHdmi_.mode != 720 ? TXT_NOW : "");
            Serial.printf("  2) 720x480%s\n", wizHdmi_.mode == 720 ? TXT_NOW : "");
            break;
        case WizZoom:
            Serial.println(TXT_WIZ_ZOOM);
            Serial.printf(TXT_WIZ_ZOOM_NO, !wizHdmi_.zoom ? TXT_NOW : "");
            Serial.printf(TXT_WIZ_ZOOM_YES, wizHdmi_.zoom ? TXT_NOW : "");
            break;
        case WizAspect:
            Serial.println(TXT_WIZ_ASPECT);
            Serial.printf(TXT_WIZ_ASPECT_NO, !wizHdmi_.aspect ? TXT_NOW : "");
            Serial.printf(TXT_WIZ_ASPECT_YES, wizHdmi_.aspect ? TXT_NOW : "");
            break;
        case WizBorder:
            Serial.println(TXT_WIZ_BORDER);
            for (size_t i = 0; i < sizeof(kBorders) / sizeof(kBorders[0]); i++)
                Serial.printf("  %u) %s%s\n", (unsigned)(i + 1), kBorders[i].name,
                              kBorders[i].color == wizHdmi_.border ? TXT_NOW : "");
            break;
        case WizFinish:
            Serial.println();
            printConfig(wizLcd_, wizHdmi_);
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
        wiz_ = WizOff;
        Serial.println(TXT_WIZ_ABORTED);
        return;
    }
    const bool keep = in[0] == 0;
    int n = 0;
    switch (wiz_) {
        case WizDriver:
            if (!keep) {
                if (!(n = parseChoice(in, VirtualLcd::driverCount()))) break;
                if (n - 1 != wizDriver_) wizLcd_.resolution[0] = 0;  // inny sterownik - jego pierwsza rozdzielczosc
                wizDriver_ = n - 1;
                strncpy(wizLcd_.driver, VirtualLcd::driverName(wizDriver_), sizeof(wizLcd_.driver) - 1);
            }
            wiz_ = WizRes;
            wizardAsk();
            return;
        case WizRes:
            if (keep) {
                strncpy(wizLcd_.resolution, VirtualLcd::findPanel(wizLcd_.driver, wizLcd_.resolution)->name,
                        sizeof(wizLcd_.resolution) - 1);
            } else {
                if (!(n = parseChoice(in, VirtualLcd::panelCount(wizDriver_)))) break;
                strncpy(wizLcd_.resolution, VirtualLcd::panel(wizDriver_, n - 1).name, sizeof(wizLcd_.resolution) - 1);
            }
            wiz_ = WizRot;
            wizardAsk();
            return;
        case WizRot:
            if (!keep) {
                if (!(n = parseChoice(in, 4))) break;
                wizLcd_.rotation = kRotations[n - 1];
            }
            wiz_ = WizScale;
            wizardAsk();
            return;
        case WizScale:
            if (!keep) {
                if (!(n = parseChoice(in, 5))) break;
                wizLcd_.scale = n - 1;
            }
            wiz_ = WizBacklight;
            wizardAsk();
            return;
        case WizBacklight:
            if (!keep) {
                if (!(n = parseChoice(in, 2))) break;
                wizLcd_.ignoreBacklight = n == 1;
            }
            wiz_ = WizMode;
            wizardAsk();
            return;
        case WizMode:
            if (!keep) {
                if (!(n = parseChoice(in, 2))) break;
                wizHdmi_.mode = n == 2 ? 720 : 640;
            }
            wiz_ = WizZoom;
            wizardAsk();
            return;
        case WizZoom:
            if (!keep) {
                if (!(n = parseChoice(in, 2))) break;
                wizHdmi_.zoom = n == 2;
            }
            wiz_ = WizAspect;
            wizardAsk();
            return;
        case WizAspect:
            if (!keep) {
                if (!(n = parseChoice(in, 2))) break;
                wizHdmi_.aspect = n == 2;
            }
            wiz_ = WizBorder;
            wizardAsk();
            return;
        case WizBorder:
            if (!keep) {
                const int count = sizeof(kBorders) / sizeof(kBorders[0]);
                if ((n = parseChoice(in, count))) {
                    wizHdmi_.border = kBorders[n - 1].color;
                } else if (strlen(in) == 6 && strspn(in, "0123456789abcdefABCDEF") == 6) {
                    wizHdmi_.border = rgb888to565(strtoul(in, nullptr, 16));
                } else {
                    break;
                }
            }
            wiz_ = WizFinish;
            wizardAsk();
            return;
        case WizFinish:
            if (keep || !(n = parseChoice(in, 3))) break;
            wiz_ = WizOff;
            if (n == 3)
                Serial.println(TXT_WIZ_CANCELLED);
            else
                wizardApply(n == 1);
            return;
        default:
            return;
    }
    Serial.println(TXT_WIZ_INVALID);
}

void SerialConsole::wizardApply(bool save) {
    const bool modeChanged = wizHdmi_.mode != hdmiSet_->mode;
    if (strcasecmp(wizLcd_.driver, lcdSet_->driver) || strcasecmp(wizLcd_.resolution, lcdSet_->resolution)) {
        if (!lcd_->selectDriver(wizLcd_.driver, wizLcd_.resolution)) Serial.println(TXT_WIZ_DRIVER_ERROR);
    }
    *lcdSet_ = wizLcd_;
    *hdmiSet_ = wizHdmi_;
    HdmiOutput::setRotation(lcdSet_->rotation);
    HdmiOutput::setScale(lcdSet_->scale);
    HdmiOutput::setBorder(hdmiSet_->border);
    HdmiOutput::setAspect(hdmiSet_->aspect);
    HdmiOutput::setZoom(hdmiSet_->zoom);
    HdmiOutput::poll();
    lcd_->setBacklightIgnored(lcdSet_->ignoreBacklight);
    Serial.printf(TXT_WIZ_APPLIED, HdmiOutput::activeScale(),
                  hdmiSet_->zoom && !HdmiOutput::activeZoom() ? TXT_WIZ_ZOOM_SKIPPED : "");
    if (HdmiOutput::waiting()) buildSplash(*lcdSet_, *hdmiSet_, true);
    if (save) Serial.println(Settings::saveLcd(*lcdSet_) && Settings::saveHdmi(*hdmiSet_) ? TXT_WIZ_SAVED : TXT_WIZ_SAVE_ERROR);
    if (modeChanged) Serial.println(save ? TXT_WIZ_MODE_AFTER_REBOOT : TXT_WIZ_MODE_NEEDS_SAVE);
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
                if (wiz_ != WizOff)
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
