#pragma once

#include <stdint.h>

#include "ConfigWizard.h"
#include "Settings.h"

class SerialConsole;
class VirtualLcd;

// ButtonMenu - settings menu on HDMI operated with three buttons (UP, DOWN, OK), the same questions as the
// console "config" wizard. Compiled only with VLCD_BUTTONS 1 in include/Config.h.
//   menu closed: hold OK 1 s = open
//   menu open:   UP / DOWN = move (the list wraps around, holding repeats), OK = choose and go on,
//                hold OK 1 s = previous question (at the first one: close), 1 minute without buttons = close
// Nothing changes until "save and apply" or "apply only" at the end.
// ButtonMenu - menu ustawien na HDMI obslugiwane trzema przyciskami (GORA, DOL, OK), pytania te same co
// w kreatorze "config" w konsoli. Kompilowane tylko przy VLCD_BUTTONS 1 w include/Config.h.
//   menu zamkniete: przytrzymanie OK 1 s = otwarcie
//   menu otwarte:   GORA / DOL = ruch (lista sie zapetla, przytrzymanie powtarza), OK = wybor i dalej,
//                   przytrzymanie OK 1 s = poprzednie pytanie (przy pierwszym: zamkniecie),
//                   minuta bez przyciskow = zamkniecie
// Nic sie nie zmienia az do "zapisz i zastosuj" albo "tylko zastosuj" na koncu.
class ButtonMenu {
public:
    // Sets the button pins (pull-up) and binds the emulator, the console and the current settings.
    // Ustawia piny przyciskow (podciaganie) i podlacza emulator, konsole i biezace ustawienia.
    void begin(VirtualLcd& lcd, SerialConsole& console, LcdSettings& lcdSettings, HdmiSettings& hdmiSettings);
    // Reads the buttons and runs the menu.
    // Czyta przyciski i prowadzi menu.
    void poll();  // rdzen 0, z loop()

private:
    // One button: debouncing and hold time.
    // Jeden przycisk: eliminacja drgan stykow i czas przytrzymania.
    struct Button {
        uint8_t pin;
        bool raw;           // ostatni odczyt / last reading
        bool pressed;       // stan po eliminacji drgan / debounced state
        bool held;          // przytrzymanie juz obsluzone / hold already handled
        uint32_t rawMs;     // zmiana odczytu / reading changed
        uint32_t actionMs;  // wcisniecie albo ostatnie powtorzenie / press or last repeat
    };
    enum Event : uint8_t { None, Press, Release };
    // What is on the screen.
    // Co jest na ekranie.
    enum View : uint8_t { Closed, Question, Message };

    static Event update(Button& b, uint32_t now);
    // Press and repeat while held (UP, DOWN).
    // Wcisniecie i powtarzanie przy przytrzymaniu (GORA, DOL).
    static bool stepped(Button& b, uint32_t now);

    void open();
    void close();
    // OK pressed shortly / held.
    // OK wcisniete krotko / przytrzymane.
    void accept();
    void goBack();
    // Moves the highlight with wrap-around.
    // Przesuwa podswietlenie, z zapetleniem.
    void move(int delta);
    // Shows the current question, cursor on the value set now.
    // Pokazuje biezace pytanie, kursor na obecnej wartosci.
    void showQuestion();
    void draw();
    // Applies the settings and shows the result.
    // Stosuje ustawienia i pokazuje wynik.
    void apply(bool save);
    void showMessage(const char* title, uint16_t color);
    // Number of rows on the list (a border colour from outside the list adds one).
    // Liczba pozycji na liscie (kolor ramki spoza listy dodaje jedna).
    int rowCount() const;
    void rowText(int row, char* buf, size_t size) const;

    VirtualLcd* lcd_ = nullptr;
    SerialConsole* console_ = nullptr;
    LcdSettings* lcdSet_ = nullptr;
    HdmiSettings* hdmiSet_ = nullptr;

    Button up_ = {}, down_ = {}, ok_ = {};
    ConfigWizard wiz_;
    View view_ = Closed;
    // Highlighted row and the row set now (-1 = none).
    // Podswietlona pozycja i pozycja obecnie ustawiona (-1 = brak).
    int cursor_ = 0;
    int current_ = -1;
    // Border colour from outside the list (set in the console), kept as an extra row.
    // Kolor ramki spoza listy (ustawiony w konsoli), zostaje jako dodatkowa pozycja.
    bool customBorder_ = false;
    uint16_t customColor_ = 0;
    // Last button action (auto-close).
    // Ostatnia akcja przyciskiem (samoczynne zamkniecie).
    uint32_t activityMs_ = 0;
};
