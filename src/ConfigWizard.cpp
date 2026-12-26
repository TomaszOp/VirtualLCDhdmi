// ConfigWizard.cpp - settings questions shared by the console and the button menu.
//
// ConfigWizard.cpp - pytania o ustawienia wspolne dla konsoli i menu na przyciskach.

#include "ConfigWizard.h"

#include <stdio.h>
#include <strings.h>

#include "VirtualLcd.h"
#include "hdmi/HdmiOutput.h"

namespace {

const uint16_t kRotations[] = {0, 90, 180, 270};

// Border colours RGB565: black, dark grey, grey, white, navy (names: TXT_BORDER_*, TXT_MENU_BORDER_*).
// Kolory ramki RGB565: czarna, ciemnoszara, szara, biala, granatowa (nazwy: TXT_BORDER_*, TXT_MENU_BORDER_*).
const uint16_t kBorders[] = {0x0000, 0x2104, 0x8410, 0xFFFF, 0x0010};
static_assert(sizeof(kBorders) / sizeof(kBorders[0]) == ConfigWizard::kBorderCount, "kBorderCount");

}  // namespace

uint16_t ConfigWizard::rotation(int option) { return kRotations[option & 3]; }

uint16_t ConfigWizard::borderColor(int option) { return kBorders[option]; }

void ConfigWizard::start(const LcdSettings& lcd, const HdmiSettings& hdmi) {
    lcd_ = lcd;
    hdmi_ = hdmi;
    driver_ = 0;  // nieznana nazwa = pierwszy sterownik / unknown name = first controller
    for (size_t i = 0; i < VirtualLcd::driverCount(); i++)
        if (!strcasecmp(VirtualLcd::driverName(i), lcd_.driver)) driver_ = (int)i;
    snprintf(lcd_.driver, sizeof(lcd_.driver), "%s", VirtualLcd::driverName(driver_));
    step_ = Driver;
}

int ConfigWizard::optionCount() const {
    switch (step_) {
        case Driver: return (int)VirtualLcd::driverCount();
        case Resolution: return (int)VirtualLcd::panelCount(driver_);
        case Rotation: return 4;
        case Scale: return 5;
        case Backlight:
        case Mode:
        case Zoom:
        case Aspect: return 2;
        case Border: return kBorderCount;
        case Finish: return 3;
        default: return 0;
    }
}

int ConfigWizard::currentOption() const {
    switch (step_) {
        case Driver: return driver_;
        case Resolution: {
            const PanelSize* cur = VirtualLcd::findPanel(lcd_.driver, lcd_.resolution);
            for (int i = 0; i < optionCount(); i++)
                if (&VirtualLcd::panel(driver_, i) == cur) return i;
            return -1;
        }
        case Rotation:
            for (int i = 0; i < 4; i++)
                if (kRotations[i] == lcd_.rotation) return i;
            return -1;
        case Scale: return lcd_.scale <= 4 ? lcd_.scale : -1;
        case Backlight: return lcd_.ignoreBacklight ? 0 : 1;
        case Mode: return hdmi_.mode == 720 ? 1 : 0;
        case Zoom: return hdmi_.zoom ? 1 : 0;
        case Aspect: return hdmi_.aspect ? 1 : 0;
        case Border:
            for (int i = 0; i < kBorderCount; i++)
                if (kBorders[i] == hdmi_.border) return i;
            return -1;
        default: return -1;
    }
}

void ConfigWizard::choose(int option) {
    if (option < 0 || option >= optionCount()) return;
    switch (step_) {
        case Driver:
            if (option != driver_) lcd_.resolution[0] = 0;  // inny sterownik - jego pierwsza rozdzielczosc
            driver_ = option;
            snprintf(lcd_.driver, sizeof(lcd_.driver), "%s", VirtualLcd::driverName(driver_));
            break;
        case Resolution:
            snprintf(lcd_.resolution, sizeof(lcd_.resolution), "%s", VirtualLcd::panel(driver_, option).name);
            break;
        case Rotation: lcd_.rotation = kRotations[option]; break;
        case Scale: lcd_.scale = option; break;
        case Backlight: lcd_.ignoreBacklight = option == 0; break;
        case Mode: hdmi_.mode = option == 1 ? 720 : 640; break;
        case Zoom: hdmi_.zoom = option; break;
        case Aspect: hdmi_.aspect = option; break;
        case Border: hdmi_.border = kBorders[option]; break;
        default: return;  // Finish: decyduje wolajacy (apply / stop)
    }
    step_ = (Step)(step_ + 1);
}

void ConfigWizard::keep() {
    if (step_ == Off || step_ == Finish) return;
    // Pusta albo nieznana rozdzielczosc = pierwsza z listy, zapisana juz z nazwy.
    if (step_ == Resolution)
        snprintf(lcd_.resolution, sizeof(lcd_.resolution), "%s",
                 VirtualLcd::findPanel(lcd_.driver, lcd_.resolution)->name);
    step_ = (Step)(step_ + 1);
}

void ConfigWizard::chooseBorder(uint16_t rgb565) {
    if (step_ != Border) return;
    hdmi_.border = rgb565;
    step_ = Finish;
}

bool ConfigWizard::back() {
    if (step_ <= Driver) return false;
    step_ = (Step)(step_ - 1);
    return true;
}

ConfigWizard::Result ConfigWizard::apply(VirtualLcd& lcd, LcdSettings& lcdSettings, HdmiSettings& hdmiSettings,
                                         bool save) {
    Result r = {true, true, hdmi_.mode != hdmiSettings.mode};
    if (strcasecmp(lcd_.driver, lcdSettings.driver) || strcasecmp(lcd_.resolution, lcdSettings.resolution))
        r.driverOk = lcd.selectDriver(lcd_.driver, lcd_.resolution);
    lcdSettings = lcd_;
    hdmiSettings = hdmi_;
    HdmiOutput::setRotation(lcdSettings.rotation);
    HdmiOutput::setScale(lcdSettings.scale);
    HdmiOutput::setBorder(hdmiSettings.border);
    HdmiOutput::setAspect(hdmiSettings.aspect);
    HdmiOutput::setZoom(hdmiSettings.zoom);
    HdmiOutput::poll();
    lcd.setBacklightIgnored(lcdSettings.ignoreBacklight);
    if (save) {
        const bool lcdOk = Settings::saveLcd(lcdSettings);
        r.saveOk = Settings::saveHdmi(hdmiSettings) && lcdOk;
    }
    step_ = Off;
    return r;
}
