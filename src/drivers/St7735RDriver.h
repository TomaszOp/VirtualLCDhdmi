#pragma once

#include "St7735Base.h"

// St7735RDriver - ST7735R; only the name differs.
// St7735RDriver - ST7735R; rozni sie tylko nazwa.
// ST7735R - wersja ukladu ST7735. Najczestszy w modulach 1,8" i 1,44" (Adafruit initR).
// Komendy obrazu takie same jak w St7735Base; rozni sie sekwencja startowa (test/SpiLcdMaster.cpp).
class St7735RDriver : public St7735Base {
public:
    // Name used in the console, settings and test profiles.
    // Nazwa w konsoli, ustawieniach i profilach testow.
    // Nazwa sterownika - takze na stronie, w ustawieniach i w profilach testow (test/SpiLcdMaster.cpp).
    static constexpr const char* kName = "ST7735R";

    // Controller name.
    // Nazwa sterownika.
    const char* name() const override { return kName; }
};
