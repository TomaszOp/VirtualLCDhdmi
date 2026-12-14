#pragma once

// Lang.h - selects the language of console messages and on-screen texts.
// Lang.h - wybiera jezyk komunikatow konsoli i napisow na ekranie.
//
// The language is set in platformio.ini (custom_language = PL / EN). tools/lang.py turns it into
// the defines VLCD_LANG_SET and VLCD_LANG_<CODE>, e.g. VLCD_LANG_EN. No define = Polish.
// Jezyk ustawia sie w platformio.ini (custom_language = PL / EN). tools/lang.py zamienia go
// na define VLCD_LANG_SET i VLCD_LANG_<KOD>, np. VLCD_LANG_EN. Brak define = polski.
//
// New language: copy lang_en.h to lang_xx.h, translate the texts (keep every TXT_ name and every
// %-placeholder in the same order), add one #elif line below, set custom_language = XX.
// Nowy jezyk: skopiowac lang_en.h do lang_xx.h, przetlumaczyc teksty (zostawic wszystkie nazwy TXT_
// i znaczniki % w tej samej kolejnosci), dopisac jedna linie #elif ponizej, ustawic custom_language = XX.
//
// Screen texts (TXT_SPLASH_*, TXT_LCD_*) use the 5x7 font: only A-Z, 0-9, space and : - . ! /
// (lower case is drawn as upper case). Console texts: ASCII only, no national characters.
// Napisy ekranowe (TXT_SPLASH_*, TXT_LCD_*) uzywaja fontu 5x7: tylko A-Z, 0-9, spacja i : - . ! /
// (male litery rysowane jako duze). Teksty konsoli: tylko ASCII, bez znakow narodowych.

#if defined(VLCD_LANG_EN)
#include "lang_en.h"
#elif defined(VLCD_LANG_PL) || !defined(VLCD_LANG_SET)
#include "lang_pl.h"
#else
#error "Nieznany jezyk / unknown language - see src/lang/Lang.h"
#endif
