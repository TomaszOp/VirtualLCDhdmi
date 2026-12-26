#pragma once

// lang_pl.h - Polish texts.
// lang_pl.h - teksty po polsku.
// Include only through lang/Lang.h. Every language file must define the same TXT_ names.
// Dolaczac tylko przez lang/Lang.h. Kazdy plik jezykowy musi definiowac te same nazwy TXT_.

#define TXT_LANG_CODE "PL"

// ---- main.cpp ----
#define TXT_MAIN_SETTINGS_LOADED "[main] Ustawienia odczytane z flasha"
#define TXT_MAIN_SETTINGS_DEFAULT "[main] Brak zapisanych ustawien - domyslne (\"config\")"
#define TXT_MAIN_NO_HDMI_MEMORY "[main] Brak pamieci na HDMI"
#define TXT_MAIN_VLCD_FAILED "[main] Start VirtualLcd nie powiodl sie"
#define TXT_MAIN_HDMI_STARTED "[main] HDMI %ux480, zegar %lu MHz\n"  // szerokosc, MHz
#define TXT_MAIN_HDMI_FAILED "[main] HDMI nie wystartowalo"
#define TXT_MAIN_CAPTURE_FAILED "[main] Przechwytywanie SPI nie wystartowalo"

// ---- VirtualLcd, FrameBuffer, Settings, Backlight, capture, hdmi ----
#define TXT_VLCD_DRIVER "[vlcd] Sterownik %s, panel %s (okno %u,%u w pamieci %ux%u)\n"
#define TXT_VLCD_UNKNOWN_DRIVER "[vlcd] Nieznany sterownik: %s\n"
#define TXT_VLCD_CORE1_TIMEOUT "[vlcd] Rdzen 1 nie obsluzyl zlecenia"
#define TXT_FB_NO_MEMORY "[fb] Brak pamieci na bufor %u B\n"
#define TXT_SETTINGS_NO_FS "[settings] LittleFS niedostepny"
#define TXT_LED_NOT_CHANNEL_B "[led] GP%d nie jest kanalem B PWM - wybierz nieparzysty GPIO\n"
#define TXT_LED_PIN "[led] Pin LED: GP%d (PWM %u)\n"
#define TXT_CAPTURE_PINS_ORDER "[capture] MOSI, D/C, SCK, CS musza byc kolejnymi GPIO"
#define TXT_CAPTURE_NO_SM "[capture] Brak wolnej maszyny PIO"
#define TXT_CAPTURE_STARTED "[capture] PIO%u SM%u: MOSI=GP%d DC=GP%d SCK=GP%d CS=GP%d RST=GP%d, DMA kanal %d\n"
#define TXT_HDMI_ZOOM_OFF "\n[hdmi] Powiekszenie 1,33 wylaczone - linia trwala za dlugo (sygnal HDMI by sie zrywal)."

// ---- konsola: wspolne ----
#define TXT_ON "wl."
#define TXT_OFF "wyl."
#define TXT_NOW "  <- teraz"
#define TXT_ROUND_SUFFIX " (okragly)"

// ---- konsola: help ----
#define TXT_HELP                                                                          \
    "Komendy:\n"                                                                          \
    "  config                      konfiguracja krok po kroku (z zapisem)\n"              \
    "  show                        aktualne ustawienia\n"                                 \
    "  status                      stan emulatora i HDMI\n"                               \
    "  drivers                     lista sterownikow i rozdzielczosci\n"                  \
    "  driver NAZWA [ROZDZ]        np. driver ST7789 135x240\n"                           \
    "  rot 0|90|180|270            obrot obrazu na HDMI\n"                                \
    "  scale 0..4                  0 = dopasuj do ekranu\n"                               \
    "  border RRGGBB               kolor ramki, np. border 202020\n"                      \
    "  zoom on|off                 powiekszenie 1,33 w obu osiach (np. 480x320 -> 640x426)\n" \
    "  aspect on|off               korekta proporcji 16:9 (sciska obraz w poziomie do 3/4)\n" \
    "  backlight on|off            on = uwzglednij pin LED, off = zawsze 100 %\n"         \
    "  mode 640|720                tryb HDMI (po save i restarcie)\n"                     \
    "  save                        zapis ustawien do flasha\n"                            \
    "  pattern                     obraz testowy aktualnego sterownika\n"                 \
    "  test [STER[/ROZDZ][@MHz]|all]  test petli zwrotnej (przewody nadajnika)\n"         \
    "  demo [STER [ROZDZ [MHz]]]   demo przez nadajnik SPI\n"                             \
    "  reboot                      restart plytki\n"

#define TXT_CON_WELCOME "[console] \"help\" - lista komend, \"config\" - konfiguracja krok po kroku"
#define TXT_CON_PROMPT_WIZARD "wybor> "

// ---- konsola: show (etykiety wyrownane do tej samej szerokosci) ----
#define TXT_CFG_HEADER "---- Ustawienia ----"
#define TXT_CFG_FOOTER "--------------------"
#define TXT_CFG_DRIVER "  Sterownik LCD : %s\n"
#define TXT_CFG_RESOLUTION "  Rozdzielczosc : %s (%ux%u, okno %u,%u%s)\n"
#define TXT_CFG_RESOLUTION_ROUND ", okragly"
#define TXT_CFG_ROTATION "  Obrot         : %u\n"
#define TXT_CFG_SCALE "  Skala         : %u\n"
#define TXT_CFG_SCALE_FIT "  Skala         : dopasuj do ekranu"
#define TXT_CFG_BACKLIGHT "  Podswietlenie : %s\n"
#define TXT_CFG_BACKLIGHT_IGNORED "pomijane (zawsze 100 %)"
#define TXT_CFG_BACKLIGHT_PIN "z pinu LED"
#define TXT_CFG_HDMI "  HDMI          : %ux480\n"
#define TXT_CFG_ZOOM "  Powiekszenie  : %s\n"
#define TXT_CFG_ZOOM_ON "1,33 (obie osie)"
#define TXT_CFG_ASPECT "  Korekta 16:9  : %s\n"
#define TXT_CFG_ASPECT_ON "wl. (poziom x3/4)"
#define TXT_CFG_BORDER "  Ramka         : %06lX\n"

// ---- ekran startowy HDMI (font 5x7: A-Z 0-9 spacja : - . ! /) ----
#define TXT_SPLASH_TITLE "VIRTUAL LCD HDMI"
#define TXT_SPLASH_SUBTITLE "SPI TO HDMI"
#define TXT_SPLASH_LCD "LCD: %s %s%s"
#define TXT_SPLASH_ROUND " OKRAGLY"
#define TXT_SPLASH_ROT_SCALE "OBROT: %u   SKALA: %uX"
#define TXT_SPLASH_ROT_FIT "OBROT: %u   SKALA: DOPASUJ"
#define TXT_SPLASH_HDMI "HDMI: %uX480%s%s   LED: %s"
#define TXT_SPLASH_LED_IGNORED "POMIJANY"
#define TXT_SPLASH_LED_MEASURED "MIERZONY"
#define TXT_SPLASH_WAITING "CZEKAM NA SYGNAL"
#define TXT_SPLASH_PINS "GPIO: MOSI-%d DC-%d SCK-%d CS-%d RST-%d"  // numery GPIO z include/Config.h
#define TXT_SPLASH_PIN_LED " LED-%d"
#define TXT_SPLASH_NOT_SAVED "BRAK ZAPISANYCH USTAWIEN - WPISZ CONFIG"

// ---- menu na przyciskach (font 5x7: A-Z 0-9 spacja : - . ! /; pytania, zapis: do 26 znakow, reszta do 52) ----
#define TXT_MENU_TITLE "USTAWIENIA"
#define TXT_MENU_SUMMARY "PODSUMOWANIE"
#define TXT_MENU_DRIVER "STEROWNIK LCD"
#define TXT_MENU_RESOLUTION "ROZDZIELCZOSC"
#define TXT_MENU_ROTATION "OBROT OBRAZU"
#define TXT_MENU_SCALE "SKALA"
#define TXT_MENU_BACKLIGHT "PODSWIETLENIE - PIN LED"
#define TXT_MENU_MODE "TRYB HDMI - PO RESTARCIE"
#define TXT_MENU_ZOOM "POWIEKSZENIE 1.33"
#define TXT_MENU_ASPECT "KOREKTA 16:9"
#define TXT_MENU_BORDER "KOLOR RAMKI"
#define TXT_MENU_FINISH "ZAPISAC"
#define TXT_MENU_NOW " - TERAZ"
#define TXT_MENU_ROUND " OKRAGLY"
#define TXT_MENU_SCALE_FIT "DOPASUJ DO EKRANU"
#define TXT_MENU_LED_IGNORE "POMIJAJ - 100"
#define TXT_MENU_LED_MEASURE "MIERZ PIN LED"
#define TXT_MENU_ZOOM_NO "BEZ POWIEKSZENIA"
#define TXT_MENU_ZOOM_YES "X1.33"
#define TXT_MENU_ASPECT_NO "BEZ KOREKTY"
#define TXT_MENU_ASPECT_YES "OBRAZ WEZSZY 3/4"
#define TXT_MENU_BORDER_BLACK "CZARNA"
#define TXT_MENU_BORDER_DARK_GRAY "CIEMNOSZARA"
#define TXT_MENU_BORDER_GRAY "SZARA"
#define TXT_MENU_BORDER_WHITE "BIALA"
#define TXT_MENU_BORDER_NAVY "GRANATOWA"
#define TXT_MENU_BORDER_CUSTOM "WLASNY %06lX"
#define TXT_MENU_BORDER_LINE "RAMKA: %06lX"
#define TXT_MENU_SAVE_APPLY "ZAPISZ I ZASTOSUJ"
#define TXT_MENU_APPLY_ONLY "TYLKO ZASTOSUJ"
#define TXT_MENU_CANCEL "ANULUJ"
#define TXT_MENU_HINT "GORA/DOL: WYBOR   OK: DALEJ   OK 1 S: WSTECZ"
#define TXT_MENU_HINT_FIRST "GORA/DOL: WYBOR   OK: DALEJ   OK 1 S: WYJSCIE"
#define TXT_MENU_OPEN_HINT "PRZYTRZYMAJ OK 1 S - USTAWIENIA"
#define TXT_MENU_SAVED "ZAPISANO"
#define TXT_MENU_APPLIED "ZASTOSOWANO"
#define TXT_MENU_CANCELLED "BEZ ZMIAN"
#define TXT_MENU_SAVE_ERROR "BLAD ZAPISU!"
#define TXT_MENU_DRIVER_ERROR "BLAD ZMIANY STEROWNIKA"
#define TXT_MENU_ZOOM_SKIPPED "POWIEKSZENIE SIE NIE MIESCI - POMINIETE"
#define TXT_MENU_MODE_AFTER_REBOOT "NOWY TRYB HDMI PO RESTARCIE"
#define TXT_MENU_MODE_NEEDS_SAVE "TRYB HDMI ZMIENI SIE PO ZAPISIE I RESTARCIE"

// ---- kreator config ----
#define TXT_WIZ_START "Konfiguracja - wpisz numer i Enter. Sam Enter = bez zmian, \"q\" = przerwij."
#define TXT_WIZ_DRIVER "\n[1/9] Sterownik LCD:"
#define TXT_WIZ_RESOLUTION "\n[2/9] Rozdzielczosc %s:\n"
#define TXT_WIZ_ROTATION "\n[3/9] Obrot obrazu na HDMI:"
#define TXT_WIZ_SCALE "\n[4/9] Skala (za duza zostanie zmniejszona do mieszczacej sie):"
#define TXT_WIZ_SCALE_FIT "  1) dopasuj do ekranu%s\n"
#define TXT_WIZ_BACKLIGHT "\n[5/9] Podswietlenie (pin LED wyswietlacza):"
#define TXT_WIZ_BACKLIGHT_IGNORE "  1) pomijaj - zawsze 100 %%%s\n"
#define TXT_WIZ_BACKLIGHT_MEASURE "  2) mierz pin LED%s\n"
#define TXT_WIZ_MODE "\n[6/9] Tryb HDMI (zmiana dziala po restarcie):"
#define TXT_WIZ_ZOOM "\n[7/9] Powiekszenie 1,33 w obu osiach (np. 480x320 -> 640x426):"
#define TXT_WIZ_ZOOM_NO "  1) bez powiekszenia%s\n"
#define TXT_WIZ_ZOOM_YES "  2) powiekszenie x1,33%s\n"
#define TXT_WIZ_ASPECT "\n[8/9] Korekta proporcji 16:9 (monitor rozciaga 4:3 do 16:9, kola wychodza jako elipsy):"
#define TXT_WIZ_ASPECT_NO "  1) bez korekty%s\n"
#define TXT_WIZ_ASPECT_YES "  2) korekta - obraz scisniety w poziomie do 3/4%s\n"
#define TXT_WIZ_BORDER "\n[9/9] Kolor ramki wokol obrazu (albo wpisz RRGGBB, np. 102030):"
#define TXT_WIZ_SAVE_APPLY "  1) Zapisz i zastosuj"
#define TXT_WIZ_APPLY_ONLY "  2) Zastosuj bez zapisu (do restartu)"
#define TXT_WIZ_CANCEL "  3) Anuluj"
#define TXT_WIZ_ABORTED "Przerwano - bez zmian."
#define TXT_WIZ_CANCELLED "Anulowano - bez zmian."
#define TXT_WIZ_INVALID "Niepoprawny wybor - wpisz numer z listy."
#define TXT_WIZ_DRIVER_ERROR "Blad zmiany sterownika"
#define TXT_WIZ_APPLIED "Zastosowano, skala na ekranie: %u%s.\n"
#define TXT_WIZ_ZOOM_SKIPPED " (x1,33 sie nie miesci - pominiete)"
#define TXT_WIZ_SAVED "Zapisano."
#define TXT_WIZ_SAVE_ERROR "Blad zapisu!"
#define TXT_WIZ_MODE_AFTER_REBOOT "Nowy tryb HDMI po restarcie (\"reboot\")."
#define TXT_WIZ_MODE_NEEDS_SAVE "Tryb HDMI zmienia sie tylko po zapisie i restarcie."

// Kolory ramki w kreatorze (kolejnosc: czarna, ciemnoszara, szara, biala, granatowa).
#define TXT_BORDER_BLACK "czarna"
#define TXT_BORDER_DARK_GRAY "ciemnoszara"
#define TXT_BORDER_GRAY "szara"
#define TXT_BORDER_WHITE "biala"
#define TXT_BORDER_NAVY "granatowa"

// ---- komendy konsoli ----
#define TXT_CMD_DRIVER_UNKNOWN "Blad: nieznany sterownik (patrz \"drivers\")"
#define TXT_CMD_SCALE_NOW "OK, skala na ekranie: %u"
#define TXT_CMD_SCALE_TOO_BIG " (wieksza sie nie miesci - w pionie pomoze \"rot 90\")"
#define TXT_CMD_ASPECT "OK, korekta 16:9 %s, skala na ekranie: %u\n"
#define TXT_CMD_ZOOM "OK, powiekszenie 1,33 %s, skala na ekranie: %u%s\n"
#define TXT_CMD_ZOOM_SKIPPED " (x1,33 sie nie miesci - pominiete, sprobuj rot 90)"
#define TXT_CMD_BACKLIGHT "OK (jasnosc na HDMI jeszcze nieobslugiwana - tylko pomiar w \"status\")"
#define TXT_CMD_MODE "OK: %ux480 po \"save\" i \"reboot\"\n"
#define TXT_CMD_SAVED "Zapisano"
#define TXT_CMD_SAVE_ERROR "Blad zapisu"
#define TXT_CMD_TEST_START "Test petli start"
#define TXT_CMD_TEST_BUSY "Blad: test juz trwa albo nadajnik wylaczony"
#define TXT_CMD_DEMO_START "Demo start"
#define TXT_CMD_DEMO_ERROR "Blad: zly sterownik albo test juz trwa"
#define TXT_CMD_UNKNOWN "Nieznana komenda - \"help\""

// ---- status ----
#define TXT_STATUS_LCD "LCD: %s %s (%ux%u, okno %u,%u)%s, on=%d inv=%d, komend %lu\n"
#define TXT_STATUS_ROUND " okragly"
#define TXT_STATUS_LED "LED: %u %% (zmierzone %u %%%s)\n"
#define TXT_STATUS_LED_IGNORED ", pomijane"
#define TXT_STATUS_SPI                                                                                    \
    "SPI: bajtow %lu, komend %lu, overruns %lu, rxStalls %lu, smRestarts %lu, obciazenie %lu %% (max %lu %%), " \
    "max %lu KB/s\n"
#define TXT_STATUS_HDMI \
    "HDMI: %ux%u, klatek %lu, skala %u, rot %u, najdluzsza linia %lu us od ostatniego \"status\" (okres 31,8 us)\n"
#define TXT_STATUS_CLOCK "Zegar: %lu MHz, wolna sterta %d B\n"

// ---- testy (log [test]) ----
#define TXT_TEST_FIX_WIRING "KONIEC: popraw polaczenia"
#define TXT_TEST_NO_DRIVER "%s: BLAD - brak sterownika"
#define TXT_TEST_UNKNOWN_DRIVER "Nieznany sterownik: %s"
#define TXT_TEST_SUMMARY "KONIEC: %d/%d OK"
#define TXT_TEST_SPI_FAILED "%s @ %lu MHz: BLAD - SPI nie wystartowal"
#define TXT_TEST_RESULT                                                                                 \
    "%s %s @ %lu.%lu MHz: %s - bledne piksele %lu/%lu, rotacja %lu/300, bajty %lu/%lu, ekran %s%s, " \
    "wysylka %lu ms (z resetem i init)"
#define TXT_TEST_ERROR "BLAD"
#define TXT_TEST_SCREEN_ON "wl."
#define TXT_TEST_SCREEN_OFF "WYL."
#define TXT_TEST_INVERTED " ODWROCONY"
#define TXT_TEST_FIRST_ERROR "  pierwszy blad: %s"
#define TXT_TEST_PIXEL_ERROR "(%u,%u) jest %04X, powinno %04X"
#define TXT_TEST_WIRES "Przewody:"
#define TXT_TEST_WIRE_MISSING "BRAK"
#define TXT_TEST_WIRE_INVERTED "ODWROCONY"

#define TXT_DEMO_NO_DRIVER "BLAD: brak sterownika %s"
#define TXT_DEMO_START_FAILED "BLAD: brak pamieci albo SPI nie wystartowal"
#define TXT_DEMO_BYTES "Bajty: wyslane %lu, odebrane %lu%s, ekran %s, przepelnienia %lu"
#define TXT_DEMO_BYTES_MATCH " (zgodne)"
#define TXT_DEMO_BYTES_DIFF " (ROZNICA)"
#define TXT_DEMO_END "KONIEC demo"
#define TXT_DEMO_RECTS_LOG "1. prostokaty: %d w %lu ms"
#define TXT_DEMO_TEXTS_LOG "2. napisy w %lu ms"
#define TXT_DEMO_CLOCK_LOG "3. zegar: %d klatek w 5 s (%d.%d fps)"

// ---- napisy demo na LCD (font 5x7: A-Z 0-9 spacja : - . ! /) ----
#define TXT_LCD_RED "CZERWONY"
#define TXT_LCD_GREEN "ZIELONY"
#define TXT_LCD_BLUE "NIEBIESKI"
#define TXT_LCD_YELLOW "ZOLTY"
#define TXT_LCD_PURPLE "FIOLETOWY"
#define TXT_LCD_ORANGE "POMARANCZOWY"
#define TXT_LCD_WHITE "BIALY"
#define TXT_LCD_SMALL_TEXT "MALY TEKST 5X7: 0123456789"
#define TXT_LCD_INVERTED "ODWROCONE KOLORY"
#define TXT_LCD_CLOCK "ZEGAR"
