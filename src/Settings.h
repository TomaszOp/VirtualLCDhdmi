#pragma once

#include <stdint.h>

// Ustawienia zapisywane w pliku na LittleFS (partycja flasha), odczytywane przy starcie.
// Zapis do flasha na chwile wstrzymuje rdzen 1 (przechwytywanie SPI) i obraz HDMI - tylko na zadanie
// (komenda "save" w konsoli USB).

// LcdSettings - emulated display and image settings (file /lcd.bin).
// LcdSettings - ustawienia emulowanego wyswietlacza i obrazu (plik /lcd.bin).
struct LcdSettings {
    // Controller name from the registry (VirtualLcd kDrivers).
    // Nazwa sterownika z rejestru (VirtualLcd kDrivers).
    char driver[16] = "ILI9341";
    // Panel resolution name, empty = first of the controller.
    // Nazwa rozdzielczosci panelu, pusta = pierwsza sterownika.
    char resolution[16] = "";  // z listy sterownika, np. "135x240"; pusta = pierwsza z listy
    // Rotation of the image on HDMI in degrees.
    // Obrot obrazu na HDMI w stopniach.
    uint16_t rotation = 0;  // 0, 90, 180, 270 (obrot obrazu na HDMI)
    // Scale on HDMI: 0 = fit, 1..4 = fixed.
    // Skala na HDMI: 0 = dopasuj, 1..4 = stala.
    uint8_t scale = 0;      // 0 = dopasuj do ekranu, 1..4 = staly mnoznik
    // true = ignore the LED pin.
    // true = pomijaj pin LED.
    bool ignoreBacklight = true;  // pomin pin LED - podswietlenie zawsze 100 %
    // Reserved for future use.
    // Zarezerwowane na przyszlosc.
    uint8_t reserved[4] = {};     // na przyszlosc (zmiana rozmiaru = stary plik ignorowany)
};

// HdmiSettings - HDMI output settings (file /hdmi.bin).
// HdmiSettings - ustawienia wyjscia HDMI (plik /hdmi.bin).
struct HdmiSettings {
    // Output width: 640 = 640x480@60, 720 = 720x480@60 (applied after reboot).
    // Szerokosc wyjscia: 640 = 640x480@60, 720 = 720x480@60 (dziala po restarcie).
    uint16_t mode = 640;       // szerokosc wyjscia: 640 (640x480@60) albo 720 (720x480@60)
    // Border colour around the image, RGB565.
    // Kolor ramki wokol obrazu, RGB565.
    uint16_t border = 0x0000;  // kolor ramki wokol obrazu, RGB565
    // Aspect correction 1.33 for 16:9 monitors: 0 = off (default), 1 = on. Takes a former reserved byte,
    // so the file size is unchanged and old settings load with 0.
    // Korekta proporcji 1,33 dla monitorow 16:9: 0 = wyl. (domyslnie), 1 = wl. Zajmuje dawny bajt rezerwy,
    // wiec rozmiar pliku sie nie zmienia i stare ustawienia wczytuja sie z 0.
    uint8_t aspect = 0;
    // Zoom 1.33 (image 4/3 larger in both axes): 0 = off (default), 1 = on. Also a former reserved byte.
    // Powiekszenie 1,33 (obraz 4/3 wiekszy w obu osiach): 0 = wyl. (domyslnie), 1 = wl. Tez dawny bajt rezerwy.
    uint8_t zoom = 0;
    // Reserved for future use.
    // Zarezerwowane na przyszlosc.
    uint8_t reserved[2] = {};
};

// Settings - loading and saving the structures in LittleFS. Header: magic "VLCD" + struct size.
// Settings - odczyt i zapis struktur w LittleFS. Naglowek: magic "VLCD" + rozmiar struktury.
namespace Settings {

// Loads LCD settings; false = no file / other version (out keeps defaults).
// Wczytuje ustawienia LCD; false = brak pliku / inna wersja (out zostaje domyslny).
// Brak pliku = wartosci domyslne ze struktury, wynik false.
bool loadLcd(LcdSettings& out);
// Saves LCD settings to flash.
// Zapisuje ustawienia LCD do flasha.
bool saveLcd(const LcdSettings& s);

// Loads HDMI settings.
// Wczytuje ustawienia HDMI.
bool loadHdmi(HdmiSettings& out);
// Saves HDMI settings to flash.
// Zapisuje ustawienia HDMI do flasha.
bool saveHdmi(const HdmiSettings& s);

}  // namespace Settings
