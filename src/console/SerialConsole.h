#pragma once

#include <stddef.h>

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

    // Wizard steps (WizOff = normal command line).
    // Kroki kreatora (WizOff = zwykla linia komend).
    // Kreator "config": krok po kroku, wybor numerem, Enter = bez zmian.
    enum WizStep : uint8_t { WizOff, WizDriver, WizRes, WizRot, WizScale, WizBacklight, WizMode, WizZoom, WizAspect, WizBorder, WizFinish };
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

    // Current wizard step.
    // Biezacy krok kreatora.
    WizStep wiz_ = WizOff;
    // Settings being edited in the wizard.
    // Ustawienia edytowane w kreatorze.
    LcdSettings wizLcd_;
    // HDMI settings being edited in the wizard.
    // Ustawienia HDMI edytowane w kreatorze.
    HdmiSettings wizHdmi_;
    // Index of the controller chosen in the wizard.
    // Indeks sterownika wybranego w kreatorze.
    int wizDriver_ = 0;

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
