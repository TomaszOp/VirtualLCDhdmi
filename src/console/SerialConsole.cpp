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

namespace {

// Text of the "help" command.
// Tekst komendy "help".
const char* kHelp =
    "Komendy:\n"
    "  config                      konfiguracja krok po kroku (z zapisem)\n"
    "  show                        aktualne ustawienia\n"
    "  status                      stan emulatora i HDMI\n"
    "  drivers                     lista sterownikow i rozdzielczosci\n"
    "  driver NAZWA [ROZDZ]        np. driver ST7789 135x240\n"
    "  rot 0|90|180|270            obrot obrazu na HDMI\n"
    "  scale 0..4                  0 = dopasuj do ekranu\n"
    "  border RRGGBB               kolor ramki, np. border 202020\n"
    "  zoom on|off                 powiekszenie 1,33 w obu osiach (np. 480x320 -> 640x426)\n"
    "  aspect on|off               korekta proporcji 16:9 (sciska obraz w poziomie do 3/4)\n"
    "  backlight on|off            on = uwzglednij pin LED, off = zawsze 100 %\n"
    "  mode 640|720                tryb HDMI (po save i restarcie)\n"
    "  save                        zapis ustawien do flasha\n"
    "  pattern                     obraz testowy aktualnego sterownika\n"
    "  test [STER[/ROZDZ][@MHz]|all]  test petli zwrotnej (przewody nadajnika)\n"
    "  demo [STER [ROZDZ [MHz]]]   demo przez nadajnik SPI\n"
    "  reboot                      restart plytki\n";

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
const BorderChoice kBorders[] = {{"czarna", 0x0000}, {"ciemnoszara", 0x2104}, {"szara", 0x8410}, {"biala", 0xFFFF},
                                 {"granatowa", 0x0010}};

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
    Serial.println("[console] \"help\" - lista komend, \"config\" - konfiguracja krok po kroku");
    prompt();
}

void SerialConsole::prompt() { Serial.print(wiz_ == WizOff ? "> " : "wybor> "); }

void SerialConsole::printConfig(const LcdSettings& lcd, const HdmiSettings& hdmi) {
    const PanelSize* p = VirtualLcd::findPanel(lcd.driver, lcd.resolution);
    Serial.println("---- Ustawienia ----");
    Serial.printf("  Sterownik LCD : %s\n", lcd.driver);
    if (p)
        Serial.printf("  Rozdzielczosc : %s (%ux%u, okno %u,%u%s)\n", p->name, p->width, p->height, p->x, p->y,
                      p->round ? ", okragly" : "");
    Serial.printf("  Obrot         : %u\n", lcd.rotation);
    if (lcd.scale)
        Serial.printf("  Skala         : %u\n", lcd.scale);
    else
        Serial.println("  Skala         : dopasuj do ekranu");
    Serial.printf("  Podswietlenie : %s\n", lcd.ignoreBacklight ? "pomijane (zawsze 100 %)" : "z pinu LED");
    Serial.printf("  HDMI          : %ux480\n", hdmi.mode);
    Serial.printf("  Powiekszenie  : %s\n", hdmi.zoom ? "1,33 (obie osie)" : "wyl.");
    Serial.printf("  Korekta 16:9  : %s\n", hdmi.aspect ? "wl. (poziom x3/4)" : "wyl.");
    Serial.printf("  Ramka         : %06lX\n", (unsigned long)rgb565to888(hdmi.border));
    Serial.println("--------------------");
}

void SerialConsole::buildSplash(const LcdSettings& lcd, const HdmiSettings& hdmi, bool saved) {
    const PanelSize* p = VirtualLcd::findPanel(lcd.driver, lcd.resolution);
    char buf[64];
    HdmiOutput::splashClear();
    HdmiOutput::splashText(0, "VIRTUALLCD HDMI", 0xFFFF, 2, true);
    snprintf(buf, sizeof(buf), "LCD: %s %s%s", lcd.driver, p ? p->name : "", p && p->round ? " OKRAGLY" : "");
    HdmiOutput::splashText(3, buf, 0x07FF);
    if (lcd.scale)
        snprintf(buf, sizeof(buf), "OBROT: %u   SKALA: %uX", lcd.rotation, lcd.scale);
    else
        snprintf(buf, sizeof(buf), "OBROT: %u   SKALA: DOPASUJ", lcd.rotation);
    HdmiOutput::splashText(4, buf, 0x07FF);
    snprintf(buf, sizeof(buf), "HDMI: %uX480%s%s   LED: %s", hdmi.mode, hdmi.zoom ? " X1.33" : "",
             hdmi.aspect ? " 16:9" : "",
             lcd.ignoreBacklight ? "POMIJANY" : "MIERZONY");
    HdmiOutput::splashText(5, buf, 0x07FF);
    HdmiOutput::splashText(7, "CZEKAM NA SYGNAL", 0xFFE0, 2, true);
    HdmiOutput::splashText(10, "MOSI-A0 DC-A1 SCK-A2 CS-A3 RST-D24 LED-D25", 0x8410, 1, true);
    if (!saved) HdmiOutput::splashText(11, "BRAK ZAPISANYCH USTAWIEN - WPISZ CONFIG", 0xFB00, 1, true);
}

void SerialConsole::wizardStart() {
    wizLcd_ = *lcdSet_;
    wizHdmi_ = *hdmiSet_;
    wizDriver_ = findDriverIndex(wizLcd_.driver);
    Serial.println("Konfiguracja - wpisz numer i Enter. Sam Enter = bez zmian, \"q\" = przerwij.");
    wiz_ = WizDriver;
    wizardAsk();
}

void SerialConsole::wizardAsk() {
    switch (wiz_) {
        case WizDriver:
            Serial.println("\n[1/9] Sterownik LCD:");
            for (size_t i = 0; i < VirtualLcd::driverCount(); i++)
                Serial.printf("  %u) %s%s\n", (unsigned)(i + 1), VirtualLcd::driverName(i),
                              (int)i == wizDriver_ ? "  <- teraz" : "");
            break;
        case WizRes: {
            Serial.printf("\n[2/9] Rozdzielczosc %s:\n", VirtualLcd::driverName(wizDriver_));
            const PanelSize* cur = VirtualLcd::findPanel(wizLcd_.driver, wizLcd_.resolution);
            for (size_t i = 0; i < VirtualLcd::panelCount(wizDriver_); i++) {
                const PanelSize& p = VirtualLcd::panel(wizDriver_, i);
                Serial.printf("  %u) %s%s%s\n", (unsigned)(i + 1), p.name, p.round ? " (okragly)" : "",
                              &p == cur ? "  <- teraz" : "");
            }
            break;
        }
        case WizRot:
            Serial.println("\n[3/9] Obrot obrazu na HDMI:");
            for (size_t i = 0; i < 4; i++)
                Serial.printf("  %u) %u%s\n", (unsigned)(i + 1), kRotations[i],
                              kRotations[i] == wizLcd_.rotation ? "  <- teraz" : "");
            break;
        case WizScale:
            Serial.println("\n[4/9] Skala (za duza zostanie zmniejszona do mieszczacej sie):");
            Serial.printf("  1) dopasuj do ekranu%s\n", wizLcd_.scale == 0 ? "  <- teraz" : "");
            for (unsigned i = 1; i <= 4; i++)
                Serial.printf("  %u) %ux%s\n", i + 1, i, wizLcd_.scale == i ? "  <- teraz" : "");
            break;
        case WizBacklight:
            Serial.println("\n[5/9] Podswietlenie (pin LED wyswietlacza):");
            Serial.printf("  1) pomijaj - zawsze 100 %%%s\n", wizLcd_.ignoreBacklight ? "  <- teraz" : "");
            Serial.printf("  2) mierz pin LED%s\n", !wizLcd_.ignoreBacklight ? "  <- teraz" : "");
            break;
        case WizMode:
            Serial.println("\n[6/9] Tryb HDMI (zmiana dziala po restarcie):");
            Serial.printf("  1) 640x480%s\n", wizHdmi_.mode != 720 ? "  <- teraz" : "");
            Serial.printf("  2) 720x480%s\n", wizHdmi_.mode == 720 ? "  <- teraz" : "");
            break;
        case WizZoom:
            Serial.println("\n[7/9] Powiekszenie 1,33 w obu osiach (np. 480x320 -> 640x426):");
            Serial.printf("  1) bez powiekszenia%s\n", !wizHdmi_.zoom ? "  <- teraz" : "");
            Serial.printf("  2) powiekszenie x1,33%s\n", wizHdmi_.zoom ? "  <- teraz" : "");
            break;
        case WizAspect:
            Serial.println("\n[8/9] Korekta proporcji 16:9 (monitor rozciaga 4:3 do 16:9, kola wychodza jako elipsy):");
            Serial.printf("  1) bez korekty%s\n", !wizHdmi_.aspect ? "  <- teraz" : "");
            Serial.printf("  2) korekta - obraz scisniety w poziomie do 3/4%s\n", wizHdmi_.aspect ? "  <- teraz" : "");
            break;
        case WizBorder:
            Serial.println("\n[9/9] Kolor ramki wokol obrazu (albo wpisz RRGGBB, np. 102030):");
            for (size_t i = 0; i < sizeof(kBorders) / sizeof(kBorders[0]); i++)
                Serial.printf("  %u) %s%s\n", (unsigned)(i + 1), kBorders[i].name,
                              kBorders[i].color == wizHdmi_.border ? "  <- teraz" : "");
            break;
        case WizFinish:
            Serial.println();
            printConfig(wizLcd_, wizHdmi_);
            Serial.println("  1) Zapisz i zastosuj");
            Serial.println("  2) Zastosuj bez zapisu (do restartu)");
            Serial.println("  3) Anuluj");
            break;
        default:
            break;
    }
}

void SerialConsole::wizardInput(const char* in) {
    if (!strcasecmp(in, "q")) {
        wiz_ = WizOff;
        Serial.println("Przerwano - bez zmian.");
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
                Serial.println("Anulowano - bez zmian.");
            else
                wizardApply(n == 1);
            return;
        default:
            return;
    }
    Serial.println("Niepoprawny wybor - wpisz numer z listy.");
}

void SerialConsole::wizardApply(bool save) {
    const bool modeChanged = wizHdmi_.mode != hdmiSet_->mode;
    if (strcasecmp(wizLcd_.driver, lcdSet_->driver) || strcasecmp(wizLcd_.resolution, lcdSet_->resolution)) {
        if (!lcd_->selectDriver(wizLcd_.driver, wizLcd_.resolution)) Serial.println("Blad zmiany sterownika");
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
    Serial.printf("Zastosowano, skala na ekranie: %u%s.\n", HdmiOutput::activeScale(),
                  hdmiSet_->zoom && !HdmiOutput::activeZoom() ? " (x1,33 sie nie miesci - pominiete)" : "");
    if (HdmiOutput::waiting()) buildSplash(*lcdSet_, *hdmiSet_, true);
    if (save) Serial.println(Settings::saveLcd(*lcdSet_) && Settings::saveHdmi(*hdmiSet_) ? "Zapisano." : "Blad zapisu!");
    if (modeChanged) Serial.println(save ? "Nowy tryb HDMI po restarcie (\"reboot\")." : "Tryb HDMI zmienia sie tylko po zapisie i restarcie.");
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
            Serial.println("Blad: nieznany sterownik (patrz \"drivers\")");
        }
    } else if (!strcasecmp(cmd, "rot") && argc >= 2) {
        lcdSet_->rotation = atoi(argv[1]);
        HdmiOutput::setRotation(lcdSet_->rotation);
        HdmiOutput::poll();
        Serial.printf("OK, skala na ekranie: %u\n", HdmiOutput::activeScale());
    } else if (!strcasecmp(cmd, "scale") && argc >= 2) {
        lcdSet_->scale = atoi(argv[1]);
        HdmiOutput::setScale(lcdSet_->scale);
        HdmiOutput::poll();
        Serial.printf("OK, skala na ekranie: %u", HdmiOutput::activeScale());
        if (lcdSet_->scale > HdmiOutput::activeScale())
            Serial.print(" (wieksza sie nie miesci - w pionie pomoze \"rot 90\")");
        Serial.println();
    } else if (!strcasecmp(cmd, "border") && argc >= 2) {
        hdmiSet_->border = rgb888to565(strtoul(argv[1], nullptr, 16));
        HdmiOutput::setBorder(hdmiSet_->border);
        Serial.println("OK");
    } else if (!strcasecmp(cmd, "aspect") && argc >= 2) {
        hdmiSet_->aspect = !strcasecmp(argv[1], "on");
        HdmiOutput::setAspect(hdmiSet_->aspect);
        HdmiOutput::poll();
        Serial.printf("OK, korekta 16:9 %s, skala na ekranie: %u\n", hdmiSet_->aspect ? "wl." : "wyl.",
                      HdmiOutput::activeScale());
    } else if (!strcasecmp(cmd, "zoom") && argc >= 2) {
        hdmiSet_->zoom = !strcasecmp(argv[1], "on");
        HdmiOutput::setZoom(hdmiSet_->zoom);
        HdmiOutput::poll();
        Serial.printf("OK, powiekszenie 1,33 %s, skala na ekranie: %u%s\n", hdmiSet_->zoom ? "wl." : "wyl.",
                      HdmiOutput::activeScale(),
                      hdmiSet_->zoom && !HdmiOutput::activeZoom() ? " (x1,33 sie nie miesci - pominiete, sprobuj rot 90)" : "");
    } else if (!strcasecmp(cmd, "backlight") && argc >= 2) {
        lcdSet_->ignoreBacklight = strcasecmp(argv[1], "on") != 0;
        lcd_->setBacklightIgnored(lcdSet_->ignoreBacklight);
        Serial.println("OK (jasnosc na HDMI jeszcze nieobslugiwana - tylko pomiar w \"status\")");
    } else if (!strcasecmp(cmd, "mode") && argc >= 2) {
        hdmiSet_->mode = atoi(argv[1]) == 720 ? 720 : 640;
        Serial.printf("OK: %ux480 po \"save\" i \"reboot\"\n", hdmiSet_->mode);
    } else if (!strcasecmp(cmd, "save")) {
        bool ok = Settings::saveLcd(*lcdSet_) && Settings::saveHdmi(*hdmiSet_);
        Serial.println(ok ? "Zapisano" : "Blad zapisu");
    } else if (!strcasecmp(cmd, "pattern")) {
        HdmiOutput::setWaiting(false);
        lcd_->runTestPattern();
        Serial.println("OK");
    } else if (!strcasecmp(cmd, "test")) {
        const char* what = argc >= 2 ? argv[1] : lcdSet_->driver;
        Serial.println(lcd_->loopback().start(what) ? "Test petli start" : "Blad: test juz trwa albo nadajnik wylaczony");
    } else if (!strcasecmp(cmd, "demo")) {
        const char* drv = argc >= 2 ? argv[1] : lcdSet_->driver;
        const char* res = argc >= 3 ? argv[2] : (argc >= 2 ? "" : lcdSet_->resolution);
        uint32_t mhz = argc >= 4 ? atoi(argv[3]) : 20;
        Serial.println(lcd_->demo().start(drv, res, mhz) ? "Demo start" : "Blad: zly sterownik albo test juz trwa");
    } else if (!strcasecmp(cmd, "reboot")) {
        Serial.flush();
        rp2040.reboot();
    } else {
        Serial.println("Nieznana komenda - \"help\"");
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
    Serial.printf("LCD: %s %s (%ux%u, okno %u,%u)%s, on=%d inv=%d, komend %lu\n", s.driver, s.resolution, s.width,
                  s.height, s.offsetX, s.offsetY, s.round ? " okragly" : "", s.displayOn, s.inverted,
                  (unsigned long)s.commands);
    Serial.printf("LED: %u %% (zmierzone %u %%%s)\n", s.backlight, s.backlightMeasured,
                  s.backlightIgnored ? ", pomijane" : "");
    const SpiCaptureStats& c = s.capture;
    Serial.printf("SPI: bajtow %lu, komend %lu, overruns %lu, rxStalls %lu, smRestarts %lu, obciazenie %lu %% (max %lu %%), "
                  "max %lu KB/s\n",
                  (unsigned long)c.bytes, (unsigned long)c.commands, (unsigned long)c.overruns,
                  (unsigned long)c.rxStalls, (unsigned long)c.smRestarts, (unsigned long)c.loadPct,
                  (unsigned long)c.peakLoadPct, (unsigned long)c.peakKBps);
    Serial.printf("HDMI: %ux%u, klatek %lu, skala %u, rot %u, najdluzsza linia %lu us od ostatniego \"status\" (okres 31,8 us)\n",
                  HdmiOutput::width(), HdmiOutput::height(), (unsigned long)HdmiOutput::frameCount(),
                  HdmiOutput::activeScale(), lcdSet_->rotation, (unsigned long)HdmiOutput::takeMaxLineUs());
    Serial.printf("Zegar: %lu MHz, wolna sterta %d B\n", (unsigned long)(rp2040.f_cpu() / 1000000),
                  rp2040.getFreeHeap());
}
