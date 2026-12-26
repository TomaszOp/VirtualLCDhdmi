#pragma once

// lang_cs.h - Czech texts.
// lang_cs.h - teksty po czesku.
// Include only through lang/Lang.h. Every language file must define the same TXT_ names.
// Dolaczac tylko przez lang/Lang.h. Kazdy plik jezykowy musi definiowac te same nazwy TXT_.

#define TXT_LANG_CODE "CS"

// ---- main.cpp ----
#define TXT_MAIN_SETTINGS_LOADED "[main] Nastaveni nacteno z flash"
#define TXT_MAIN_SETTINGS_DEFAULT "[main] Zadne ulozene nastaveni - vychozi hodnoty (\"config\")"
#define TXT_MAIN_NO_HDMI_MEMORY "[main] Nedostatek pameti pro HDMI"
#define TXT_MAIN_VLCD_FAILED "[main] Spusteni VirtualLcd selhalo"
#define TXT_MAIN_HDMI_STARTED "[main] HDMI %ux480, takt %lu MHz\n"
#define TXT_MAIN_HDMI_FAILED "[main] HDMI se nespustilo"
#define TXT_MAIN_CAPTURE_FAILED "[main] Zachytavani SPI se nespustilo"

// ---- VirtualLcd, FrameBuffer, Settings, Backlight, capture, hdmi ----
#define TXT_VLCD_DRIVER "[vlcd] Radic %s, panel %s (okno %u,%u v pameti %ux%u)\n"
#define TXT_VLCD_UNKNOWN_DRIVER "[vlcd] Neznamy radic: %s\n"
#define TXT_VLCD_CORE1_TIMEOUT "[vlcd] Jadro 1 nevyridilo pozadavek"
#define TXT_FB_NO_MEMORY "[fb] Nedostatek pameti pro buffer %u B\n"
#define TXT_SETTINGS_NO_FS "[settings] LittleFS neni k dispozici"
#define TXT_LED_NOT_CHANNEL_B "[led] GP%d neni kanal B PWM - zvolte lichy GPIO\n"
#define TXT_LED_PIN "[led] Pin LED: GP%d (PWM %u)\n"
#define TXT_CAPTURE_PINS_ORDER "[capture] MOSI, D/C, SCK, CS musi byt po sobe jdouci GPIO"
#define TXT_CAPTURE_NO_SM "[capture] Zadny volny stavovy automat PIO"
#define TXT_CAPTURE_STARTED "[capture] PIO%u SM%u: MOSI=GP%d DC=GP%d SCK=GP%d CS=GP%d RST=GP%d, kanal DMA %d\n"
#define TXT_HDMI_ZOOM_OFF "\n[hdmi] Zvetseni 1,33 vypnuto - radek trval prilis dlouho (signal HDMI by vypadaval)."

// ---- console: common ----
#define TXT_ON "zap."
#define TXT_OFF "vyp."
#define TXT_NOW "  <- nyni"
#define TXT_ROUND_SUFFIX " (kulaty)"

// ---- console: help ----
#define TXT_HELP \
    "Prikazy:\n" \
    "  config                      nastaveni krok za krokem (s ulozenim)\n" \
    "  show                        aktualni nastaveni\n" \
    "  status                      stav emulatoru a HDMI\n" \
    "  drivers                     seznam radicu a rozliseni\n" \
    "  driver NAME [RES]           napr. driver ST7789 135x240\n" \
    "  rot 0|90|180|270            otoceni obrazu na HDMI\n" \
    "  scale 0..4                  0 = prizpusobit obrazovce\n" \
    "  border RRGGBB               barva ramecku, napr. border 202020\n" \
    "  zoom on|off                 zvetseni 1,33 v obou osach (napr. 480x320 -> 640x426)\n" \
    "  aspect on|off               korekce pomeru 16:9 (zuzi obraz vodorovne na 3/4)\n" \
    "  backlight on|off            on = respektovat pin LED, off = vzdy 100 %\n" \
    "  mode 640|720                rezim HDMI (po save a restartu)\n" \
    "  save                        ulozit nastaveni do flash\n" \
    "  pattern                     testovaci obraz aktualniho radice\n" \
    "  test [DRV[/RES][@MHz]|all]  test zpetne smycky (vodice vysilace)\n" \
    "  demo [DRV [RES [MHz]]]      demo pres vysilac SPI\n" \
    "  reboot                      restart desky\n"

#define TXT_CON_WELCOME "[console] \"help\" - seznam prikazu, \"config\" - nastaveni krok za krokem"
#define TXT_CON_PROMPT_WIZARD "volba> "

// ---- console: show (labels padded to the same width) ----
#define TXT_CFG_HEADER "---- Nastaveni -----"
#define TXT_CFG_FOOTER "--------------------"
#define TXT_CFG_DRIVER "  Radic LCD     : %s\n"
#define TXT_CFG_RESOLUTION "  Rozliseni     : %s (%ux%u, okno %u,%u%s)\n"
#define TXT_CFG_RESOLUTION_ROUND ", kulaty"
#define TXT_CFG_ROTATION "  Otoceni       : %u\n"
#define TXT_CFG_SCALE "  Meritko       : %u\n"
#define TXT_CFG_SCALE_FIT "  Meritko       : prizpusobit obrazovce"
#define TXT_CFG_BACKLIGHT "  Podsviceni    : %s\n"
#define TXT_CFG_BACKLIGHT_IGNORED "ignorovano (vzdy 100 %)"
#define TXT_CFG_BACKLIGHT_PIN "z pinu LED"
#define TXT_CFG_HDMI "  HDMI          : %ux480\n"
#define TXT_CFG_ZOOM "  Zvetseni      : %s\n"
#define TXT_CFG_ZOOM_ON "1,33 (obe osy)"
#define TXT_CFG_ASPECT "  Korekce 16:9  : %s\n"
#define TXT_CFG_ASPECT_ON "zap. (vodorovne x3/4)"
#define TXT_CFG_BORDER "  Ramecek       : %06lX\n"

// ---- HDMI boot screen (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_SPLASH_TITLE "VIRTUAL LCD HDMI"
#define TXT_SPLASH_SUBTITLE "SPI TO HDMI"
#define TXT_SPLASH_LCD "LCD: %s %s%s"
#define TXT_SPLASH_ROUND " KULATY"
#define TXT_SPLASH_ROT_SCALE "OTOCENI: %u   MERITKO: %uX"
#define TXT_SPLASH_ROT_FIT "OTOCENI: %u   MERITKO: AUTO"
#define TXT_SPLASH_HDMI "HDMI: %uX480%s%s   LED: %s"
#define TXT_SPLASH_LED_IGNORED "IGNOROVAN"
#define TXT_SPLASH_LED_MEASURED "MEREN"
#define TXT_SPLASH_WAITING "CEKAM NA SIGNAL"
#define TXT_SPLASH_PINS "GPIO: MOSI-%d DC-%d SCK-%d CS-%d RST-%d"  // GPIO numbers from include/Config.h
#define TXT_SPLASH_PIN_LED " LED-%d"
#define TXT_SPLASH_NOT_SAVED "ZADNE ULOZENE NASTAVENI - ZADEJTE CONFIG"

// ---- button menu (font 5x7: A-Z 0-9 space : - . ! /; questions, save result: up to 26 chars, others up to 52) ----
#define TXT_MENU_TITLE "NASTAVENI"
#define TXT_MENU_SUMMARY "SOUHRN"
#define TXT_MENU_DRIVER "RADIC LCD"
#define TXT_MENU_RESOLUTION "ROZLISENI"
#define TXT_MENU_ROTATION "OTOCENI OBRAZU"
#define TXT_MENU_SCALE "MERITKO"
#define TXT_MENU_BACKLIGHT "PODSVICENI - PIN LED"
#define TXT_MENU_MODE "REZIM HDMI - PO RESTARTU"
#define TXT_MENU_ZOOM "ZVETSENI 1.33"
#define TXT_MENU_ASPECT "KOREKCE 16:9"
#define TXT_MENU_BORDER "BARVA RAMECKU"
#define TXT_MENU_FINISH "ULOZIT"
#define TXT_MENU_NOW " - NYNI"
#define TXT_MENU_ROUND " KULATY"
#define TXT_MENU_SCALE_FIT "PRIZPUSOBIT"
#define TXT_MENU_LED_IGNORE "IGNOROVAT - 100"
#define TXT_MENU_LED_MEASURE "MERIT PIN LED"
#define TXT_MENU_ZOOM_NO "BEZ ZVETSENI"
#define TXT_MENU_ZOOM_YES "X1.33"
#define TXT_MENU_ASPECT_NO "BEZ KOREKCE"
#define TXT_MENU_ASPECT_YES "UZSI OBRAZ 3/4"
#define TXT_MENU_BORDER_BLACK "CERNA"
#define TXT_MENU_BORDER_DARK_GRAY "TMAVE SEDA"
#define TXT_MENU_BORDER_GRAY "SEDA"
#define TXT_MENU_BORDER_WHITE "BILA"
#define TXT_MENU_BORDER_NAVY "NAMORNICKA MODRA"
#define TXT_MENU_BORDER_CUSTOM "VLASTNI %06lX"
#define TXT_MENU_BORDER_LINE "RAMECEK: %06lX"
#define TXT_MENU_SAVE_APPLY "ULOZIT A POUZIT"
#define TXT_MENU_APPLY_ONLY "JEN POUZIT"
#define TXT_MENU_CANCEL "ZRUSIT"
#define TXT_MENU_HINT "NAHORU/DOLU: VYBER   OK: DALSI   OK 1 S: ZPET"
#define TXT_MENU_HINT_FIRST "NAHORU/DOLU: VYBER   OK: DALSI   OK 1 S: KONEC"
#define TXT_MENU_OPEN_HINT "PODRZTE OK 1 S - NASTAVENI"
#define TXT_MENU_SAVED "ULOZENO"
#define TXT_MENU_APPLIED "POUZITO"
#define TXT_MENU_CANCELLED "BEZE ZMEN"
#define TXT_MENU_SAVE_ERROR "CHYBA UKLADANI!"
#define TXT_MENU_DRIVER_ERROR "CHYBA ZMENY RADICE"
#define TXT_MENU_ZOOM_SKIPPED "ZVETSENI SE NEVEJDE - VYNECHANO"
#define TXT_MENU_MODE_AFTER_REBOOT "NOVY REZIM HDMI PO RESTARTU"
#define TXT_MENU_MODE_NEEDS_SAVE "REZIM HDMI SE ZMENI PO ULOZENI A RESTARTU"

// ---- config wizard ----
#define TXT_WIZ_START "Nastaveni - zadejte cislo a Enter. Jen Enter = beze zmeny, \"q\" = prerusit."
#define TXT_WIZ_DRIVER "\n[1/9] Radic LCD:"
#define TXT_WIZ_RESOLUTION "\n[2/9] Rozliseni %s:\n"
#define TXT_WIZ_ROTATION "\n[3/9] Otoceni obrazu na HDMI:"
#define TXT_WIZ_SCALE "\n[4/9] Meritko (prilis velke se zmensi na takove, ktere se vejde):"
#define TXT_WIZ_SCALE_FIT "  1) prizpusobit obrazovce%s\n"
#define TXT_WIZ_BACKLIGHT "\n[5/9] Podsviceni (pin LED displeje):"
#define TXT_WIZ_BACKLIGHT_IGNORE "  1) ignorovat - vzdy 100 %%%s\n"
#define TXT_WIZ_BACKLIGHT_MEASURE "  2) merit pin LED%s\n"
#define TXT_WIZ_MODE "\n[6/9] Rezim HDMI (projevi se po restartu):"
#define TXT_WIZ_ZOOM "\n[7/9] Zvetseni 1,33 v obou osach (napr. 480x320 -> 640x426):"
#define TXT_WIZ_ZOOM_NO "  1) bez zvetseni%s\n"
#define TXT_WIZ_ZOOM_YES "  2) zvetseni x1,33%s\n"
#define TXT_WIZ_ASPECT "\n[8/9] Korekce pomeru 16:9 (monitor roztahuje 4:3 na 16:9, kruhy vychazeji jako elipsy):"
#define TXT_WIZ_ASPECT_NO "  1) bez korekce%s\n"
#define TXT_WIZ_ASPECT_YES "  2) korekce - obraz vodorovne zuzeny na 3/4%s\n"
#define TXT_WIZ_BORDER "\n[9/9] Barva ramecku kolem obrazu (nebo zadejte RRGGBB, napr. 102030):"
#define TXT_WIZ_SAVE_APPLY "  1) Ulozit a pouzit"
#define TXT_WIZ_APPLY_ONLY "  2) Pouzit bez ulozeni (do restartu)"
#define TXT_WIZ_CANCEL "  3) Zrusit"
#define TXT_WIZ_ABORTED "Preruseno - beze zmen."
#define TXT_WIZ_CANCELLED "Zruseno - beze zmen."
#define TXT_WIZ_INVALID "Neplatna volba - zadejte cislo ze seznamu."
#define TXT_WIZ_DRIVER_ERROR "Chyba zmeny radice"
#define TXT_WIZ_APPLIED "Pouzito, meritko na obrazovce: %u%s.\n"
#define TXT_WIZ_ZOOM_SKIPPED " (x1,33 se nevejde - vynechano)"
#define TXT_WIZ_SAVED "Ulozeno."
#define TXT_WIZ_SAVE_ERROR "Chyba ukladani!"
#define TXT_WIZ_MODE_AFTER_REBOOT "Novy rezim HDMI po restartu (\"reboot\")."
#define TXT_WIZ_MODE_NEEDS_SAVE "Rezim HDMI se zmeni jen po ulozeni a restartu."

// Border colours in the wizard (order: black, dark grey, grey, white, navy).
#define TXT_BORDER_BLACK "cerna"
#define TXT_BORDER_DARK_GRAY "tmave seda"
#define TXT_BORDER_GRAY "seda"
#define TXT_BORDER_WHITE "bila"
#define TXT_BORDER_NAVY "namornicka modra"

// ---- console commands ----
#define TXT_CMD_DRIVER_UNKNOWN "Chyba: neznamy radic (viz \"drivers\")"
#define TXT_CMD_SCALE_NOW "OK, meritko na obrazovce: %u"
#define TXT_CMD_SCALE_TOO_BIG " (vetsi se nevejde - na vysku pomuze \"rot 90\")"
#define TXT_CMD_ASPECT "OK, korekce 16:9 %s, meritko na obrazovce: %u\n"
#define TXT_CMD_ZOOM "OK, zvetseni 1,33 %s, meritko na obrazovce: %u%s\n"
#define TXT_CMD_ZOOM_SKIPPED " (x1,33 se nevejde - vynechano, zkuste rot 90)"
#define TXT_CMD_BACKLIGHT "OK (jas na HDMI zatim neni podporovan - jen mereni v \"status\")"
#define TXT_CMD_MODE "OK: %ux480 po \"save\" a \"reboot\"\n"
#define TXT_CMD_SAVED "Ulozeno"
#define TXT_CMD_SAVE_ERROR "Chyba ukladani"
#define TXT_CMD_TEST_START "Test smycky spusten"
#define TXT_CMD_TEST_BUSY "Chyba: test uz bezi nebo je vysilac vypnuty"
#define TXT_CMD_DEMO_START "Demo spusteno"
#define TXT_CMD_DEMO_ERROR "Chyba: spatny radic nebo test uz bezi"
#define TXT_CMD_UNKNOWN "Neznamy prikaz - \"help\""

// ---- status ----
#define TXT_STATUS_LCD "LCD: %s %s (%ux%u, okno %u,%u)%s, on=%d inv=%d, prikazu %lu\n"
#define TXT_STATUS_ROUND " kulaty"
#define TXT_STATUS_LED "LED: %u %% (namereno %u %%%s)\n"
#define TXT_STATUS_LED_IGNORED ", ignorovano"
#define TXT_STATUS_SPI \
    "SPI: bajtu %lu, prikazu %lu, overruns %lu, rxStalls %lu, smRestarts %lu, zatizeni %lu %% (max %lu %%), " \
    "max %lu KB/s\n"
#define TXT_STATUS_HDMI \
    "HDMI: %ux%u, snimku %lu, meritko %u, rot %u, nejdelsi radek %lu us od posledniho \"status\" (perioda 31,8 us)\n"
#define TXT_STATUS_CLOCK "Takt: %lu MHz, volna halda %d B\n"

// ---- tests ([test] log) ----
#define TXT_TEST_FIX_WIRING "KONEC: opravte zapojeni"
#define TXT_TEST_NO_DRIVER "%s: CHYBA - chybi radic"
#define TXT_TEST_UNKNOWN_DRIVER "Neznamy radic: %s"
#define TXT_TEST_SUMMARY "KONEC: %d/%d OK"
#define TXT_TEST_SPI_FAILED "%s @ %lu MHz: CHYBA - SPI se nespustilo"
#define TXT_TEST_RESULT \
    "%s %s @ %lu.%lu MHz: %s - chybne pixely %lu/%lu, otoceni %lu/300, bajty %lu/%lu, displej %s%s, " \
    "odeslani %lu ms (s resetem a init)"
#define TXT_TEST_ERROR "CHYBA"
#define TXT_TEST_SCREEN_ON "zap."
#define TXT_TEST_SCREEN_OFF "VYP."
#define TXT_TEST_INVERTED " INVERTOVANY"
#define TXT_TEST_FIRST_ERROR "  prvni chyba: %s"
#define TXT_TEST_PIXEL_ERROR "(%u,%u) je %04X, ma byt %04X"
#define TXT_TEST_WIRES "Vodice:"
#define TXT_TEST_WIRE_MISSING "CHYBI"
#define TXT_TEST_WIRE_INVERTED "INVERTOVANY"

#define TXT_DEMO_NO_DRIVER "CHYBA: chybi radic %s"
#define TXT_DEMO_START_FAILED "CHYBA: nedostatek pameti nebo SPI se nespustilo"
#define TXT_DEMO_BYTES "Bajty: odeslano %lu, prijato %lu%s, displej %s, preteceni %lu"
#define TXT_DEMO_BYTES_MATCH " (shoda)"
#define TXT_DEMO_BYTES_DIFF " (ROZDIL)"
#define TXT_DEMO_END "KONEC dema"
#define TXT_DEMO_RECTS_LOG "1. obdelniky: %d za %lu ms"
#define TXT_DEMO_TEXTS_LOG "2. texty za %lu ms"
#define TXT_DEMO_CLOCK_LOG "3. hodiny: %d snimku za 5 s (%d.%d fps)"

// ---- demo texts on the LCD (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_LCD_RED "CERVENA"
#define TXT_LCD_GREEN "ZELENA"
#define TXT_LCD_BLUE "MODRA"
#define TXT_LCD_YELLOW "ZLUTA"
#define TXT_LCD_PURPLE "FIALOVA"
#define TXT_LCD_ORANGE "ORANZOVA"
#define TXT_LCD_WHITE "BILA"
#define TXT_LCD_SMALL_TEXT "MALY TEXT 5X7: 0123456789"
#define TXT_LCD_INVERTED "INVERZNI BARVY"
#define TXT_LCD_CLOCK "HODINY"
