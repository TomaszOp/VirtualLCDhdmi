#pragma once

#include <stddef.h>
#include <stdint.h>

#include "Settings.h"

class VirtualLcd;

// ConfigWizard - the settings questions without any texts: order of the steps, choices, chosen values, applying.
// Shared by the console wizard ("config") and the button menu, so both ask the same questions.
// ConfigWizard - pytania o ustawienia bez tekstow: kolejnosc krokow, opcje, wybrane wartosci, zastosowanie.
// Wspolne dla kreatora w konsoli ("config") i menu na przyciskach, wiec oba pytaja o to samo.
class ConfigWizard {
public:
    // Steps in the order of the questions. Off = not running, Finish = summary and save.
    // Kroki w kolejnosci pytan. Off = nie dziala, Finish = podsumowanie i zapis.
    enum Step : uint8_t { Off, Driver, Resolution, Rotation, Scale, Backlight, Mode, Zoom, Aspect, Border, Finish };
    // Number of questions (without Finish).
    // Liczba pytan (bez Finish).
    static constexpr int kQuestions = Border;
    // Number of border colours on the list.
    // Liczba kolorow ramki na liscie.
    static constexpr int kBorderCount = 5;

    // Result of apply().
    // Wynik apply().
    struct Result {
        // Controller changed correctly (or no change needed).
        // Sterownik zmieniony poprawnie (albo bez zmiany).
        bool driverOk;
        // Written to flash (true also when saving was not requested).
        // Zapisane we flashu (true takze, gdy zapis nie byl zadany).
        bool saveOk;
        // HDMI mode differs from the previous one - works after saving and a restart.
        // Tryb HDMI inny niz poprzednio - dziala po zapisie i restarcie.
        bool modeChanged;
    };

    // Copies the settings and goes to the first question.
    // Kopiuje ustawienia i przechodzi do pierwszego pytania.
    void start(const LcdSettings& lcd, const HdmiSettings& hdmi);
    // Ends without changes.
    // Konczy bez zmian.
    void stop() { step_ = Off; }
    bool active() const { return step_ != Off; }
    Step step() const { return step_; }

    // Number of choices of the current question.
    // Liczba opcji biezacego pytania.
    int optionCount() const;
    // Index of the choice set now, -1 = value outside the list (e.g. RRGGBB border).
    // Indeks obecnie ustawionej opcji, -1 = wartosc spoza listy (np. ramka RRGGBB).
    int currentOption() const;
    // Sets the choice (0..optionCount()-1) and goes to the next question.
    // Ustawia opcje (0..optionCount()-1) i przechodzi do nastepnego pytania.
    void choose(int option);
    // Next question, value unchanged.
    // Nastepne pytanie, wartosc bez zmian.
    void keep();
    // Sets any border colour and goes to the next question.
    // Ustawia dowolny kolor ramki i przechodzi do nastepnego pytania.
    void chooseBorder(uint16_t rgb565);
    // Previous question, false = already at the first one.
    // Poprzednie pytanie, false = jestesmy przy pierwszym.
    bool back();

    // Applies the edited settings to the emulator and HDMI, optionally saves them, ends the wizard.
    // lcdSettings / hdmiSettings = the current settings, overwritten here.
    // Stosuje ustawienia w emulatorze i na HDMI, opcjonalnie zapisuje, konczy kreator.
    // lcdSettings / hdmiSettings = biezace ustawienia, tu nadpisywane.
    Result apply(VirtualLcd& lcd, LcdSettings& lcdSettings, HdmiSettings& hdmiSettings, bool save);

    // Settings being edited.
    // Ustawienia edytowane.
    const LcdSettings& lcd() const { return lcd_; }
    const HdmiSettings& hdmi() const { return hdmi_; }
    // Index of the chosen controller in the VirtualLcd registry.
    // Indeks wybranego sterownika w rejestrze VirtualLcd.
    int driverIndex() const { return driver_; }

    // Rotation of the given choice in degrees.
    // Obrot danej opcji w stopniach.
    static uint16_t rotation(int option);
    // Border colour of the given choice (0..kBorderCount-1), RGB565.
    // Kolor ramki danej opcji (0..kBorderCount-1), RGB565.
    static uint16_t borderColor(int option);

private:
    Step step_ = Off;
    LcdSettings lcd_;
    HdmiSettings hdmi_;
    int driver_ = 0;
};
