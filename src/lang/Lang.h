#pragma once

// Lang.h - selects the language of console messages and on-screen texts.
// Lang.h - wybiera jezyk komunikatow konsoli i napisow na ekranie.
//
// The language is set in platformio.ini (custom_language = PL / EN / DE / FR / ES / CS / RU). tools/lang.py turns it into
// the defines VLCD_LANG_SET and VLCD_LANG_<CODE>, e.g. VLCD_LANG_EN. No define = Polish.
// Jezyk ustawia sie w platformio.ini (custom_language = PL / EN / DE / FR / ES / CS / RU). tools/lang.py zamienia go
// na define VLCD_LANG_SET i VLCD_LANG_<KOD>, np. VLCD_LANG_EN. Brak define = polski.
//
// New language: copy lang_en.h to lang_xx.h, translate the texts (keep every TXT_ name and every
// %-placeholder in the same order), add one #elif line below, set custom_language = XX.
// Nowy jezyk: skopiowac lang_en.h do lang_xx.h, przetlumaczyc teksty (zostawic wszystkie nazwy TXT_
// i znaczniki % w tej samej kolejnosci), dopisac jedna linie #elif ponizej, ustawic custom_language = XX.
//
// Screen texts (TXT_SPLASH_*, TXT_LCD_*) use the 5x7 font: only A-Z, 0-9, space and : - . ! /
// (lower case is drawn as upper case), so national letters are written without diacritics and
// Russian is transliterated. Console texts: ASCII without diacritics (PL, EN, DE, FR, ES, CS);
// Russian uses Cyrillic in UTF-8 (the console of pio device monitor shows it).
// Napisy ekranowe (TXT_SPLASH_*, TXT_LCD_*) uzywaja fontu 5x7: tylko A-Z, 0-9, spacja i : - . ! /
// (male litery rysowane jako duze), wiec litery narodowe bez znakow diakrytycznych, a rosyjski
// w transliteracji. Teksty konsoli: ASCII bez znakow diakrytycznych (PL, EN, DE, FR, ES, CS);
// rosyjski cyrylica w UTF-8 (konsola pio device monitor ja pokazuje).

#if defined(VLCD_LANG_EN)
#include "lang_en.h"
#elif defined(VLCD_LANG_DE)
#include "lang_de.h"
#elif defined(VLCD_LANG_FR)
#include "lang_fr.h"
#elif defined(VLCD_LANG_ES)
#include "lang_es.h"
#elif defined(VLCD_LANG_CS)
#include "lang_cs.h"
#elif defined(VLCD_LANG_RU)
#include "lang_ru.h"
#elif defined(VLCD_LANG_PL) || !defined(VLCD_LANG_SET)
#include "lang_pl.h"
#else
#error "Nieznany jezyk / unknown language - see src/lang/Lang.h"
#endif
