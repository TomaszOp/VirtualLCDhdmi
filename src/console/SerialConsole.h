#pragma once

#include <stddef.h>

#include "ConfigWizard.h"
#include "Settings.h"

class VirtualLcd;

// SerialConsole - USB serial console: command line with echo, the "config" wizard, settings printout
// and the HDMI boot screen contents.
// SerialConsole - konsola USB: linia komend z echem, kreator "config", wypisywanie ustawien
// i tresc ekranu startowego HDMI.
// Konsola przez USB CDC (monitor portu szeregowego, 115200): zmiana ustawien i testy bez WiFi.
// Komenda "help" wypisuje liste. Linie koncza sie Enterem (CR lub LF).
class SerialConsole {
public:
    // Binds the emulator and the settings, prints the hint and the prompt.
    // Podlacza emulator i ustawienia, wypisuje podpowiedz i znak zachety.
    void begin(VirtualLcd& lcd, LcdSettings& lcdSettings, HdmiSettings& hdmiSettings);
    // Reads characters (echo, Backspace) and executes complete lines.
    // Czyta znaki (echo, Backspace) i wykonuje pelne linie.
    void poll();  // rdzen 0, z loop()
    // Prints the settings.
    // Wypisuje ustawienia.
    // Wypisuje ustawienia (start plytki, komenda "show").
    static void printConfig(const LcdSettings& lcd, const HdmiSettings& hdmi);
    // Fills the HDMI boot screen.
    // Wypelnia ekran startowy HDMI.
    // Ekran startowy na HDMI: ustawienia LCD + "CZEKAM NA SYGNAL" (do pierwszych danych SPI).
    static void buildSplash(const LcdSettings& lcd, const HdmiSettings& hdmi, bool saved);
    // Draws the boot screen again (the "not saved" note as in the last buildSplash).
    // Rysuje ekran startowy ponownie (dopisek o braku zapisu jak w ostatnim buildSplash).
    static void rebuildSplash(const LcdSettings& lcd, const HdmiSettings& hdmi);
    // Settings are saved now - rebuildSplash leaves out the "not saved" note.
    // Ustawienia sa juz zapisane - rebuildSplash pomija dopisek o braku zapisu.
    static void markSplashSaved();
    // Writes 3 rows with the settings (LCD, rotation/scale, HDMI/LED) into the screen bitmap.
    // Wpisuje 3 wiersze z ustawieniami (LCD, obrot/skala, HDMI/LED) do bitmapy ekranu.
    static void splashSettings(uint8_t row, const LcdSettings& lcd, const HdmiSettings& hdmi);

    // Is the "config" wizard running? / aborts it (the button menu takes over).
    // Czy trwa kreator "config"? / przerywa go (przejmuje menu na przyciskach).
    bool wizardActive() const { return wiz_.active(); }
    void abortWizard();

private:
    // Splits the line into words and runs the command.
    // Dzieli linie na slowa i wykonuje komende.
    void execute(char* line);
    // "status" command.
    // Komenda "status".
    void printStatus();
    // "drivers" command.
    // Komenda "drivers".
    void printDrivers();

    // "config" wizard: step by step, choice by number, Enter = keep. Questions and values: ConfigWizard.
    // Kreator "config": krok po kroku, wybor numerem, Enter = bez zmian. Pytania i wartosci: ConfigWizard.
    // Copies the settings and starts the wizard.
    // Kopiuje ustawienia i startuje kreator.
    void wizardStart();
    // Prints the numbered choices of the current step.
    // Wypisuje numerowane opcje biezacego kroku.
    void wizardAsk();
    // Handles the answer: number, Enter = keep, q = abort.
    // Obsluguje odpowiedz: numer, Enter = bez zmian, q = przerwij.
    void wizardInput(const char* in);  // pusty tekst = Enter
    // Applies the wizard settings, optionally saves to flash.
    // Stosuje ustawienia z kreatora, opcjonalnie zapisuje do flasha.
    void wizardApply(bool save);
    // Prints "> " or "wybor> " in the wizard.
    // Wypisuje "> " albo "wybor> " w kreatorze.
    void prompt();

    // Wizard state and the settings being edited.
    // Stan kreatora i edytowane ustawienia.
    ConfigWizard wiz_;

    // Emulator.
    // Emulator.
    VirtualLcd* lcd_ = nullptr;
    // Current LCD settings (shared with main.cpp).
    // Biezace ustawienia LCD (wspolne z main.cpp).
    LcdSettings* lcdSet_ = nullptr;
    // Current HDMI settings.
    // Biezace ustawienia HDMI.
    HdmiSettings* hdmiSet_ = nullptr;
    // Line being typed.
    // Wpisywana linia.
    char line_[96] = {};
    // Characters in line_.
    // Liczba znakow w line_.
    size_t len_ = 0;
};
