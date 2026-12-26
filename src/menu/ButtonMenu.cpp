// ButtonMenu.cpp - settings menu on HDMI operated with buttons.
//
// ButtonMenu.cpp - menu ustawien na HDMI obslugiwane przyciskami.

#include "Config.h"

#if VLCD_BUTTONS

#include "ButtonMenu.h"

#include <Arduino.h>
#include <initializer_list>
#include <stdio.h>
#include <string.h>

#include "VirtualLcd.h"
#include "console/SerialConsole.h"
#include "hdmi/HdmiOutput.h"
#include "lang/Lang.h"

namespace {

constexpr uint32_t kDebounceMs = 20;
constexpr uint32_t kHoldMs = 1000;          // przytrzymanie OK / holding OK
constexpr uint32_t kRepeatDelayMs = 500;    // GORA/DOL: pierwsze powtorzenie / UP/DOWN: first repeat
constexpr uint32_t kRepeatMs = 150;         // ... kolejne / ... next ones
constexpr uint32_t kCloseMs = 60000;        // bez przyciskow / without buttons
constexpr uint32_t kMessageMs = 5000;

// Bitmap 320x140: 14 text rows (the menu uses 12), 52 characters in size 1, 26 in size 2 (with the margin).
// Bitmapa 320x140: 14 wierszy tekstu (menu uzywa 12), 52 znaki w rozmiarze 1, 26 w rozmiarze 2 (z marginesem).
constexpr size_t kChars1 = 52;
constexpr size_t kChars2 = 25;  // 26. znak zajalby miejsce paska przewijania / the 26th would hit the scroll bar
constexpr uint8_t kListRow = 3, kListRows = 8;
constexpr uint8_t kFinishListRow = 5, kFinishListRows = 6;
constexpr uint8_t kHintRow = 11;

constexpr uint16_t kWhite = 0xFFFF, kGray = 0x8410, kYellow = 0xFFE0, kCyan = 0x07FF, kGreen = 0x07E0, kOrange = 0xFB00;

const char* const kBorderNames[ConfigWizard::kBorderCount] = {TXT_MENU_BORDER_BLACK, TXT_MENU_BORDER_DARK_GRAY,
                                                              TXT_MENU_BORDER_GRAY, TXT_MENU_BORDER_WHITE,
                                                              TXT_MENU_BORDER_NAVY};

// RGB565 -> RRGGBB.
// RGB565 -> RRGGBB.
unsigned long rgb888(uint16_t c) {
    const uint32_t r = (c >> 11) & 0x1F, g = (c >> 5) & 0x3F, b = c & 0x1F;
    return ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
}

const char* questionText(ConfigWizard::Step step) {
    switch (step) {
        case ConfigWizard::Driver: return TXT_MENU_DRIVER;
        case ConfigWizard::Resolution: return TXT_MENU_RESOLUTION;
        case ConfigWizard::Rotation: return TXT_MENU_ROTATION;
        case ConfigWizard::Scale: return TXT_MENU_SCALE;
        case ConfigWizard::Backlight: return TXT_MENU_BACKLIGHT;
        case ConfigWizard::Mode: return TXT_MENU_MODE;
        case ConfigWizard::Zoom: return TXT_MENU_ZOOM;
        case ConfigWizard::Aspect: return TXT_MENU_ASPECT;
        case ConfigWizard::Border: return TXT_MENU_BORDER;
        default: return TXT_MENU_FINISH;
    }
}

}  // namespace

void ButtonMenu::begin(VirtualLcd& lcd, SerialConsole& console, LcdSettings& lcdSettings, HdmiSettings& hdmiSettings) {
    lcd_ = &lcd;
    console_ = &console;
    lcdSet_ = &lcdSettings;
    hdmiSet_ = &hdmiSettings;
    up_.pin = Config::kButtonUp;
    down_.pin = Config::kButtonDown;
    ok_.pin = Config::kButtonOk;
    for (const Button* b : {&up_, &down_, &ok_}) pinMode(b->pin, INPUT_PULLUP);
}

ButtonMenu::Event ButtonMenu::update(Button& b, uint32_t now) {
    const bool raw = digitalRead(b.pin) == LOW;
    if (raw != b.raw) {
        b.raw = raw;
        b.rawMs = now;
    }
    if (raw == b.pressed || now - b.rawMs < kDebounceMs) return None;
    b.pressed = raw;
    b.held = false;
    b.actionMs = now;
    return raw ? Press : Release;
}

bool ButtonMenu::stepped(Button& b, uint32_t now) {
    if (update(b, now) == Press) return true;
    if (!b.pressed || now - b.actionMs < (b.held ? kRepeatMs : kRepeatDelayMs)) return false;
    b.held = true;
    b.actionMs = now;
    return true;
}

void ButtonMenu::poll() {
    if (!lcd_) return;
    const uint32_t now = millis();
    const bool up = stepped(up_, now), down = stepped(down_, now);
    const bool wasHeld = ok_.held;
    const Event okEvent = update(ok_, now);
    const bool okShort = okEvent == Release && !wasHeld;
    const bool okLong = ok_.pressed && !ok_.held && now - ok_.actionMs >= kHoldMs;
    if (okLong) ok_.held = true;
    if (up || down || ok_.pressed || okEvent == Release) activityMs_ = now;

    switch (view_) {
        case Closed:
            if (okLong) open();
            break;
        case Question:
            if (console_->wizardActive() || now - activityMs_ >= kCloseMs) {
                close();  // kreator w konsoli przejmuje / the console wizard takes over
            } else if (okLong) {
                goBack();
            } else if (okShort) {
                accept();
            } else if (up != down) {
                move(up ? -1 : 1);
            }
            break;
        case Message:
            if (up || down || okShort || now - activityMs_ >= kMessageMs) close();
            break;
    }
}

void ButtonMenu::open() {
    console_->abortWizard();
    wiz_.start(*lcdSet_, *hdmiSet_);
    // Is the border colour on the list?
    // Czy kolor ramki jest na liscie?
    customBorder_ = true;
    customColor_ = hdmiSet_->border;
    for (int i = 0; i < ConfigWizard::kBorderCount; i++)
        if (ConfigWizard::borderColor(i) == customColor_) customBorder_ = false;
    view_ = Question;
    showQuestion();
    HdmiOutput::setMenu(true);
}

void ButtonMenu::close() {
    wiz_.stop();
    view_ = Closed;
    if (HdmiOutput::waiting()) SerialConsole::rebuildSplash(*lcdSet_, *hdmiSet_);
    HdmiOutput::setMenu(false);
}

void ButtonMenu::accept() {
    if (wiz_.step() == ConfigWizard::Finish) {
        if (cursor_ == 2) {
            wiz_.stop();
            showMessage(TXT_MENU_CANCELLED, kWhite);
        } else {
            apply(cursor_ == 0);
        }
        return;
    }
    if (cursor_ >= wiz_.optionCount())
        wiz_.chooseBorder(customColor_);
    else
        wiz_.choose(cursor_);
    showQuestion();
}

void ButtonMenu::goBack() {
    if (wiz_.back())
        showQuestion();
    else
        close();
}

void ButtonMenu::move(int delta) {
    const int n = rowCount();
    cursor_ = (cursor_ + delta + n) % n;
    draw();
}

int ButtonMenu::rowCount() const {
    return wiz_.optionCount() + (wiz_.step() == ConfigWizard::Border && customBorder_ ? 1 : 0);
}

void ButtonMenu::showQuestion() {
    current_ = wiz_.currentOption();
    if (current_ < 0 && wiz_.step() == ConfigWizard::Border) current_ = wiz_.optionCount();
    cursor_ = current_ < 0 ? 0 : current_;
    draw();
}

void ButtonMenu::rowText(int row, char* buf, size_t size) const {
    const char* now = row == current_ ? TXT_MENU_NOW : "";
    switch (wiz_.step()) {
        case ConfigWizard::Driver:
            snprintf(buf, size, "%s%s", VirtualLcd::driverName(row), now);
            break;
        case ConfigWizard::Resolution: {
            const PanelSize& p = VirtualLcd::panel(wiz_.driverIndex(), row);
            snprintf(buf, size, "%s%s%s", p.name, p.round ? TXT_MENU_ROUND : "", now);
            break;
        }
        case ConfigWizard::Rotation:
            snprintf(buf, size, "%u%s", ConfigWizard::rotation(row), now);
            break;
        case ConfigWizard::Scale:
            if (row)
                snprintf(buf, size, "%dX%s", row, now);
            else
                snprintf(buf, size, "%s%s", TXT_MENU_SCALE_FIT, now);
            break;
        case ConfigWizard::Backlight:
            snprintf(buf, size, "%s%s", row ? TXT_MENU_LED_MEASURE : TXT_MENU_LED_IGNORE, now);
            break;
        case ConfigWizard::Mode:
            snprintf(buf, size, "%s%s", row ? "720X480" : "640X480", now);
            break;
        case ConfigWizard::Zoom:
            snprintf(buf, size, "%s%s", row ? TXT_MENU_ZOOM_YES : TXT_MENU_ZOOM_NO, now);
            break;
        case ConfigWizard::Aspect:
            snprintf(buf, size, "%s%s", row ? TXT_MENU_ASPECT_YES : TXT_MENU_ASPECT_NO, now);
            break;
        case ConfigWizard::Border:
            if (row < ConfigWizard::kBorderCount) {
                snprintf(buf, size, "%s%s", kBorderNames[row], now);
            } else {
                const int len = snprintf(buf, size, TXT_MENU_BORDER_CUSTOM, rgb888(customColor_));
                if (len > 0 && (size_t)len < size) snprintf(buf + len, size - len, "%s", now);
            }
            break;
        default:
            snprintf(buf, size, "%s",
                     row == 0 ? TXT_MENU_SAVE_APPLY : row == 1 ? TXT_MENU_APPLY_ONLY : TXT_MENU_CANCEL);
            break;
    }
}

void ButtonMenu::draw() {
    const bool finish = wiz_.step() == ConfigWizard::Finish;
    char buf[64], right[24];
    HdmiOutput::splashClear();

    // Header: title on the left, question number on the right.
    // Naglowek: tytul z lewej, numer pytania z prawej.
    if (finish)
        snprintf(right, sizeof(right), "%s", TXT_MENU_SUMMARY);
    else
        snprintf(right, sizeof(right), "%d/%d", (int)wiz_.step(), ConfigWizard::kQuestions);
    snprintf(buf, sizeof(buf), "%-*s%s", (int)(kChars1 - strlen(right)), TXT_MENU_TITLE, right);
    HdmiOutput::splashText(0, buf, kGray);

    if (finish) {
        SerialConsole::splashSettings(1, wiz_.lcd(), wiz_.hdmi());
        snprintf(buf, sizeof(buf), TXT_MENU_BORDER_LINE, rgb888(wiz_.hdmi().border));
        HdmiOutput::splashText(4, buf, kCyan);
    } else {
        HdmiOutput::splashText(1, questionText(wiz_.step()), kYellow, 2);
    }

    // List in double size when everything fits, otherwise in single size; longer lists scroll.
    // Lista w podwojnym rozmiarze, gdy wszystko sie miesci, inaczej w pojedynczym; dluzsze listy sie przewijaja.
    const int n = rowCount();
    const int listRow = finish ? kFinishListRow : kListRow, listRows = finish ? kFinishListRows : kListRows;
    int size = n * 2 <= listRows ? 2 : 1;
    for (int i = 0; i < n && size == 2; i++) {
        rowText(i, buf, sizeof(buf));
        if (strlen(buf) > kChars2) size = 1;
    }
    const int visible = listRows / size;
    int first = 0;
    if (n > visible) {
        first = cursor_ - visible / 2;
        if (first < 0) first = 0;
        if (first > n - visible) first = n - visible;
    }
    for (int i = first; i < n && i < first + visible; i++) {
        const uint8_t row = listRow + (i - first) * size;
        rowText(i, buf, sizeof(buf));
        if (i == cursor_)
            HdmiOutput::splashTextInverse(row, buf, kWhite, size);
        else
            HdmiOutput::splashText(row, buf, kWhite, size);
    }
    if (n > visible) {
        const int h = listRows * 10 - 2;
        HdmiOutput::splashFill(316, listRow * 10 + h * first / n, 4, h * visible / n, kWhite);
    }

    HdmiOutput::splashText(kHintRow, wiz_.step() == ConfigWizard::Driver ? TXT_MENU_HINT_FIRST : TXT_MENU_HINT, kGray);
}

void ButtonMenu::showMessage(const char* title, uint16_t color) {
    HdmiOutput::splashClear();
    HdmiOutput::splashText(4, title, color, 2, true);
    view_ = Message;
    activityMs_ = millis();
}

void ButtonMenu::apply(bool save) {
    const ConfigWizard::Result r = wiz_.apply(*lcd_, *lcdSet_, *hdmiSet_, save);
    showMessage(!r.saveOk ? TXT_MENU_SAVE_ERROR : save ? TXT_MENU_SAVED : TXT_MENU_APPLIED,
                r.saveOk ? kGreen : kOrange);
    if (save && r.saveOk) SerialConsole::markSplashSaved();
    uint8_t row = 7;
    if (!r.driverOk) HdmiOutput::splashText(row++, TXT_MENU_DRIVER_ERROR, kOrange, 1, true);
    // Scale 0 = no image yet (display off), then nothing is known about the zoom.
    // Skala 0 = jeszcze bez obrazu (ekran wylaczony), wtedy o powiekszeniu nic nie wiadomo.
    if (hdmiSet_->zoom && HdmiOutput::activeScale() && !HdmiOutput::activeZoom())
        HdmiOutput::splashText(row++, TXT_MENU_ZOOM_SKIPPED, kWhite, 1, true);
    if (r.modeChanged)
        HdmiOutput::splashText(row++, save && r.saveOk ? TXT_MENU_MODE_AFTER_REBOOT : TXT_MENU_MODE_NEEDS_SAVE, kWhite,
                               1, true);
}

#endif  // VLCD_BUTTONS
