#pragma once

// Lang.h - selects the language of console messages and on-screen texts.
// Lang.h - wybiera jezyk komunikatow konsoli i napisow na ekranie.
//
// The language is set in include/Config.h: #define VLCD_LANGUAGE VLCD_LANG_EN.
// Jezyk ustawia sie w include/Config.h: #define VLCD_LANGUAGE VLCD_LANG_PL.
//
// New language: copy lang_en.h to lang_xx.h, translate the texts (keep every TXT_ name and every
// %-placeholder in the same order), add below one number VLCD_LANG_XX and one #elif line,
// set VLCD_LANGUAGE to VLCD_LANG_XX.
// Nowy jezyk: skopiowac lang_en.h do lang_xx.h, przetlumaczyc teksty (zostawic wszystkie nazwy TXT_
// i znaczniki % w tej samej kolejnosci), dopisac ponizej numer VLCD_LANG_XX i jedna linie #elif,
// ustawic VLCD_LANGUAGE na VLCD_LANG_XX.
//
// Screen texts (TXT_SPLASH_*, TXT_MENU_*, TXT_LCD_*) use the 5x7 font: only A-Z, 0-9, space and : - . ! /
// (lower case is drawn as upper case), so national letters are written without diacritics and
// Russian is transliterated. Console texts: ASCII without diacritics (PL, EN, DE, FR, ES, CS);
// Russian uses Cyrillic in UTF-8 (the console of pio device monitor shows it).
// Napisy ekranowe (TXT_SPLASH_*, TXT_MENU_*, TXT_LCD_*) uzywaja fontu 5x7: tylko A-Z, 0-9, spacja i : - . ! /
// (male litery rysowane jako duze), wiec litery narodowe bez znakow diakrytycznych, a rosyjski
// w transliteracji. Teksty konsoli: ASCII bez znakow diakrytycznych (PL, EN, DE, FR, ES, CS);
// rosyjski cyrylica w UTF-8 (konsola pio device monitor ja pokazuje).

#include "Config.h"

#define VLCD_LANG_PL 1
#define VLCD_LANG_EN 2
#define VLCD_LANG_DE 3
#define VLCD_LANG_FR 4
#define VLCD_LANG_ES 5
#define VLCD_LANG_CS 6
#define VLCD_LANG_RU 7

#if VLCD_LANGUAGE == VLCD_LANG_PL
#include "lang_pl.h"
#elif VLCD_LANGUAGE == VLCD_LANG_EN
#include "lang_en.h"
#elif VLCD_LANGUAGE == VLCD_LANG_DE
#include "lang_de.h"
#elif VLCD_LANGUAGE == VLCD_LANG_FR
#include "lang_fr.h"
#elif VLCD_LANGUAGE == VLCD_LANG_ES
#include "lang_es.h"
#elif VLCD_LANGUAGE == VLCD_LANG_CS
#include "lang_cs.h"
#elif VLCD_LANGUAGE == VLCD_LANG_RU
#include "lang_ru.h"
#else
#error "Config.h: nieznany jezyk VLCD_LANGUAGE / unknown language - see src/lang/Lang.h"
#endif
