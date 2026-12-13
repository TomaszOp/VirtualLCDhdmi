#pragma once

#include "St7735Base.h"

// St7735Driver - ST7735 (first chip version); only the name differs.
// St7735Driver - ST7735 (pierwsza wersja ukladu); rozni sie tylko nazwa.
// ST7735 - wersja ukladu ST7735. Pierwsza wersja ukladu (Adafruit initB, rzadko spotykana).
// Komendy obrazu takie same jak w St7735Base; rozni sie sekwencja startowa (test/SpiLcdMaster.cpp).
class St7735Driver : public St7735Base {
public:
    // Name used in the console, settings and test profiles.
    // Nazwa w konsoli, ustawieniach i profilach testow.
    // Nazwa sterownika - takze na stronie, w ustawieniach i w profilach testow (test/SpiLcdMaster.cpp).
    static constexpr const char* kName = "ST7735";

    // Controller name.
    // Nazwa sterownika.
    const char* name() const override { return kName; }
};
