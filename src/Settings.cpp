// Settings.cpp - settings files in LittleFS.
//
// Settings.cpp - pliki ustawien w LittleFS.

#include "Settings.h"

#include <Arduino.h>
#include <LittleFS.h>
#include "lang/Lang.h"

namespace {

// File header magic.
// Znacznik naglowka pliku.
constexpr uint32_t kMagic = 0x564C4344;  // "VLCD"
constexpr const char* kLcdFile = "/lcd.bin";
constexpr const char* kHdmiFile = "/hdmi.bin";

// LittleFS mounted.
// LittleFS zamontowany.
bool s_mounted = false;

// Mounts LittleFS on first use (formats an empty partition).
// Montuje LittleFS przy pierwszym uzyciu (formatuje pusta partycje).
bool mount() {
    if (!s_mounted) s_mounted = LittleFS.begin();  // przy pierwszym uzyciu partycja jest formatowana
    if (!s_mounted) Serial.println(TXT_SETTINGS_NO_FS);
    return s_mounted;
}

// Plik: [magic][rozmiar struktury][struktura] - inna wersja struktury = wartosci domyslne.
template <typename T>
// Reads a structure; checks magic and size.
// Czyta strukture; sprawdza magic i rozmiar.
bool load(const char* path, T& out) {
    if (!mount()) return false;
    File f = LittleFS.open(path, "r");
    if (!f) return false;
    uint32_t head[2] = {};
    T tmp;
    bool ok = f.read((uint8_t*)head, sizeof(head)) == sizeof(head) && head[0] == kMagic && head[1] == sizeof(T) &&
              f.read((uint8_t*)&tmp, sizeof(T)) == sizeof(T);
    f.close();
    if (ok) out = tmp;
    return ok;
}

template <typename T>
// Writes header + structure.
// Zapisuje naglowek + strukture.
bool save(const char* path, const T& s) {
    if (!mount()) return false;
    File f = LittleFS.open(path, "w");
    if (!f) return false;
    uint32_t head[2] = {kMagic, sizeof(T)};
    bool ok = f.write((const uint8_t*)head, sizeof(head)) == sizeof(head) &&
              f.write((const uint8_t*)&s, sizeof(T)) == sizeof(T);
    f.close();
    return ok;
}

}  // namespace

namespace Settings {

bool loadLcd(LcdSettings& out) {
    bool ok = load(kLcdFile, out);
    out.driver[sizeof(out.driver) - 1] = 0;
    out.resolution[sizeof(out.resolution) - 1] = 0;
    return ok;
}

bool saveLcd(const LcdSettings& s) { return save(kLcdFile, s); }

bool loadHdmi(HdmiSettings& out) { return load(kHdmiFile, out); }

bool saveHdmi(const HdmiSettings& s) { return save(kHdmiFile, s); }

}  // namespace Settings
