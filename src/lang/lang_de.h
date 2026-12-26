#pragma once

// lang_de.h - German texts.
// lang_de.h - teksty po niemiecku.
// Include only through lang/Lang.h. Every language file must define the same TXT_ names.
// Dolaczac tylko przez lang/Lang.h. Kazdy plik jezykowy musi definiowac te same nazwy TXT_.

#define TXT_LANG_CODE "DE"

// ---- main.cpp ----
#define TXT_MAIN_SETTINGS_LOADED "[main] Einstellungen aus dem Flash geladen"
#define TXT_MAIN_SETTINGS_DEFAULT "[main] Keine gespeicherten Einstellungen - Standardwerte (\"config\")"
#define TXT_MAIN_NO_HDMI_MEMORY "[main] Nicht genug Speicher fuer HDMI"
#define TXT_MAIN_VLCD_FAILED "[main] Start von VirtualLcd fehlgeschlagen"
#define TXT_MAIN_HDMI_STARTED "[main] HDMI %ux480, Takt %lu MHz\n"
#define TXT_MAIN_HDMI_FAILED "[main] HDMI nicht gestartet"
#define TXT_MAIN_CAPTURE_FAILED "[main] SPI-Erfassung nicht gestartet"

// ---- VirtualLcd, FrameBuffer, Settings, Backlight, capture, hdmi ----
#define TXT_VLCD_DRIVER "[vlcd] Controller %s, Panel %s (Fenster %u,%u im Speicher %ux%u)\n"
#define TXT_VLCD_UNKNOWN_DRIVER "[vlcd] Unbekannter Controller: %s\n"
#define TXT_VLCD_CORE1_TIMEOUT "[vlcd] Kern 1 hat die Anfrage nicht bearbeitet"
#define TXT_FB_NO_MEMORY "[fb] Nicht genug Speicher fuer Puffer %u B\n"
#define TXT_SETTINGS_NO_FS "[settings] LittleFS nicht verfuegbar"
#define TXT_LED_NOT_CHANNEL_B "[led] GP%d ist kein PWM-Kanal B - ungeraden GPIO waehlen\n"
#define TXT_LED_PIN "[led] LED-Pin: GP%d (PWM %u)\n"
#define TXT_CAPTURE_PINS_ORDER "[capture] MOSI, D/C, SCK, CS muessen aufeinanderfolgende GPIOs sein"
#define TXT_CAPTURE_NO_SM "[capture] Keine freie PIO-State-Machine"
#define TXT_CAPTURE_STARTED "[capture] PIO%u SM%u: MOSI=GP%d DC=GP%d SCK=GP%d CS=GP%d RST=GP%d, DMA-Kanal %d\n"
#define TXT_HDMI_ZOOM_OFF "\n[hdmi] Zoom 1,33 abgeschaltet - eine Zeile dauerte zu lange (das HDMI-Signal wuerde abreissen)."

// ---- console: common ----
#define TXT_ON "ein"
#define TXT_OFF "aus"
#define TXT_NOW "  <- aktuell"
#define TXT_ROUND_SUFFIX " (rund)"

// ---- console: help ----
#define TXT_HELP \
    "Befehle:\n" \
    "  config                      schrittweise Einrichtung (mit Speichern)\n" \
    "  show                        aktuelle Einstellungen\n" \
    "  status                      Zustand von Emulator und HDMI\n" \
    "  drivers                     Liste der Controller und Aufloesungen\n" \
    "  driver NAME [RES]           z.B. driver ST7789 135x240\n" \
    "  rot 0|90|180|270            Bilddrehung auf HDMI\n" \
    "  scale 0..4                  0 = an Bildschirm anpassen\n" \
    "  border RRGGBB               Rahmenfarbe, z.B. border 202020\n" \
    "  zoom on|off                 Zoom 1,33 in beiden Achsen (z.B. 480x320 -> 640x426)\n" \
    "  aspect on|off               16:9-Korrektur (staucht das Bild horizontal auf 3/4)\n" \
    "  backlight on|off            on = LED-Pin beachten, off = immer 100 %\n" \
    "  mode 640|720                HDMI-Modus (nach save und Neustart)\n" \
    "  save                        Einstellungen im Flash speichern\n" \
    "  pattern                     Testbild des aktuellen Controllers\n" \
    "  test [DRV[/RES][@MHz]|all]  Loopback-Test (Kabel des Senders)\n" \
    "  demo [DRV [RES [MHz]]]      Demo ueber den SPI-Sender\n" \
    "  reboot                      Platine neu starten\n"

#define TXT_CON_WELCOME "[console] \"help\" - Befehlsliste, \"config\" - schrittweise Einrichtung"
#define TXT_CON_PROMPT_WIZARD "Auswahl> "

// ---- console: show (labels padded to the same width) ----
#define TXT_CFG_HEADER "-- Einstellungen ---"
#define TXT_CFG_FOOTER "--------------------"
#define TXT_CFG_DRIVER "  LCD-Controller   : %s\n"
#define TXT_CFG_RESOLUTION "  Aufloesung       : %s (%ux%u, Fenster %u,%u%s)\n"
#define TXT_CFG_RESOLUTION_ROUND ", rund"
#define TXT_CFG_ROTATION "  Drehung          : %u\n"
#define TXT_CFG_SCALE "  Skalierung       : %u\n"
#define TXT_CFG_SCALE_FIT "  Skalierung       : an Bildschirm anpassen"
#define TXT_CFG_BACKLIGHT "  Hintergrundlicht : %s\n"
#define TXT_CFG_BACKLIGHT_IGNORED "ignoriert (immer 100 %)"
#define TXT_CFG_BACKLIGHT_PIN "vom LED-Pin"
#define TXT_CFG_HDMI "  HDMI             : %ux480\n"
#define TXT_CFG_ZOOM "  Zoom             : %s\n"
#define TXT_CFG_ZOOM_ON "1,33 (beide Achsen)"
#define TXT_CFG_ASPECT "  16:9-Korrektur   : %s\n"
#define TXT_CFG_ASPECT_ON "ein (horizontal x3/4)"
#define TXT_CFG_BORDER "  Rahmen           : %06lX\n"

// ---- HDMI boot screen (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_SPLASH_TITLE "VIRTUAL LCD HDMI"
#define TXT_SPLASH_SUBTITLE "SPI TO HDMI"
#define TXT_SPLASH_LCD "LCD: %s %s%s"
#define TXT_SPLASH_ROUND " RUND"
#define TXT_SPLASH_ROT_SCALE "DREHUNG: %u   SKALA: %uX"
#define TXT_SPLASH_ROT_FIT "DREHUNG: %u   SKALA: AUTO"
#define TXT_SPLASH_HDMI "HDMI: %uX480%s%s   LED: %s"
#define TXT_SPLASH_LED_IGNORED "IGNORIERT"
#define TXT_SPLASH_LED_MEASURED "GEMESSEN"
#define TXT_SPLASH_WAITING "WARTE AUF SIGNAL"
#define TXT_SPLASH_PINS "GPIO: MOSI-%d DC-%d SCK-%d CS-%d RST-%d"  // GPIO numbers from include/Config.h
#define TXT_SPLASH_PIN_LED " LED-%d"
#define TXT_SPLASH_NOT_SAVED "KEINE EINSTELLUNGEN GESPEICHERT - CONFIG EINGEBEN"

// ---- button menu (font 5x7: A-Z 0-9 space : - . ! /; questions, save result: up to 26 chars, others up to 52) ----
#define TXT_MENU_TITLE "EINSTELLUNGEN"
#define TXT_MENU_SUMMARY "UEBERSICHT"
#define TXT_MENU_DRIVER "LCD-CONTROLLER"
#define TXT_MENU_RESOLUTION "AUFLOESUNG"
#define TXT_MENU_ROTATION "BILDDREHUNG"
#define TXT_MENU_SCALE "SKALIERUNG"
#define TXT_MENU_BACKLIGHT "HINTERGRUNDLICHT - LED"
#define TXT_MENU_MODE "HDMI-MODUS NACH NEUSTART"
#define TXT_MENU_ZOOM "ZOOM 1.33"
#define TXT_MENU_ASPECT "16:9-KORREKTUR"
#define TXT_MENU_BORDER "RAHMENFARBE"
#define TXT_MENU_FINISH "SPEICHERN"
#define TXT_MENU_NOW " - JETZT"
#define TXT_MENU_ROUND " RUND"
#define TXT_MENU_SCALE_FIT "AN BILDSCHIRM"
#define TXT_MENU_LED_IGNORE "IGNORIEREN - 100"
#define TXT_MENU_LED_MEASURE "LED-PIN MESSEN"
#define TXT_MENU_ZOOM_NO "OHNE ZOOM"
#define TXT_MENU_ZOOM_YES "X1.33"
#define TXT_MENU_ASPECT_NO "OHNE KORREKTUR"
#define TXT_MENU_ASPECT_YES "BILD SCHMALER 3/4"
#define TXT_MENU_BORDER_BLACK "SCHWARZ"
#define TXT_MENU_BORDER_DARK_GRAY "DUNKELGRAU"
#define TXT_MENU_BORDER_GRAY "GRAU"
#define TXT_MENU_BORDER_WHITE "WEISS"
#define TXT_MENU_BORDER_NAVY "MARINEBLAU"
#define TXT_MENU_BORDER_CUSTOM "EIGENE %06lX"
#define TXT_MENU_BORDER_LINE "RAHMEN: %06lX"
#define TXT_MENU_SAVE_APPLY "SPEICHERN UND ANWENDEN"
#define TXT_MENU_APPLY_ONLY "NUR ANWENDEN"
#define TXT_MENU_CANCEL "ABBRECHEN"
#define TXT_MENU_HINT "AUF/AB: WAHL   OK: WEITER   OK 1 S: ZURUECK"
#define TXT_MENU_HINT_FIRST "AUF/AB: WAHL   OK: WEITER   OK 1 S: ENDE"
#define TXT_MENU_OPEN_HINT "OK 1 S HALTEN - EINSTELLUNGEN"
#define TXT_MENU_SAVED "GESPEICHERT"
#define TXT_MENU_APPLIED "ANGEWENDET"
#define TXT_MENU_CANCELLED "KEINE AENDERUNGEN"
#define TXT_MENU_SAVE_ERROR "SPEICHERFEHLER!"
#define TXT_MENU_DRIVER_ERROR "FEHLER BEIM CONTROLLERWECHSEL"
#define TXT_MENU_ZOOM_SKIPPED "ZOOM PASST NICHT - UEBERSPRUNGEN"
#define TXT_MENU_MODE_AFTER_REBOOT "NEUER HDMI-MODUS NACH NEUSTART"
#define TXT_MENU_MODE_NEEDS_SAVE "HDMI-MODUS ERST NACH SPEICHERN UND NEUSTART"

// ---- config wizard ----
#define TXT_WIZ_START "Einrichtung - Nummer eingeben und Enter. Nur Enter = keine Aenderung, \"q\" = abbrechen."
#define TXT_WIZ_DRIVER "\n[1/9] LCD-Controller:"
#define TXT_WIZ_RESOLUTION "\n[2/9] Aufloesung %s:\n"
#define TXT_WIZ_ROTATION "\n[3/9] Bilddrehung auf HDMI:"
#define TXT_WIZ_SCALE "\n[4/9] Skalierung (zu gross wird auf eine passende verkleinert):"
#define TXT_WIZ_SCALE_FIT "  1) an Bildschirm anpassen%s\n"
#define TXT_WIZ_BACKLIGHT "\n[5/9] Hintergrundlicht (LED-Pin des Displays):"
#define TXT_WIZ_BACKLIGHT_IGNORE "  1) ignorieren - immer 100 %%%s\n"
#define TXT_WIZ_BACKLIGHT_MEASURE "  2) LED-Pin messen%s\n"
#define TXT_WIZ_MODE "\n[6/9] HDMI-Modus (wirkt nach Neustart):"
#define TXT_WIZ_ZOOM "\n[7/9] Zoom 1,33 in beiden Achsen (z.B. 480x320 -> 640x426):"
#define TXT_WIZ_ZOOM_NO "  1) ohne Zoom%s\n"
#define TXT_WIZ_ZOOM_YES "  2) Zoom x1,33%s\n"
#define TXT_WIZ_ASPECT "\n[8/9] 16:9-Korrektur (der Monitor streckt 4:3 auf 16:9, Kreise werden zu Ellipsen):"
#define TXT_WIZ_ASPECT_NO "  1) ohne Korrektur%s\n"
#define TXT_WIZ_ASPECT_YES "  2) Korrektur - Bild horizontal auf 3/4 gestaucht%s\n"
#define TXT_WIZ_BORDER "\n[9/9] Rahmenfarbe um das Bild (oder RRGGBB eingeben, z.B. 102030):"
#define TXT_WIZ_SAVE_APPLY "  1) Speichern und anwenden"
#define TXT_WIZ_APPLY_ONLY "  2) Anwenden ohne Speichern (bis zum Neustart)"
#define TXT_WIZ_CANCEL "  3) Abbrechen"
#define TXT_WIZ_ABORTED "Abgebrochen - keine Aenderungen."
#define TXT_WIZ_CANCELLED "Verworfen - keine Aenderungen."
#define TXT_WIZ_INVALID "Ungueltige Auswahl - Nummer aus der Liste eingeben."
#define TXT_WIZ_DRIVER_ERROR "Fehler beim Wechsel des Controllers"
#define TXT_WIZ_APPLIED "Angewendet, Skalierung auf dem Bildschirm: %u%s.\n"
#define TXT_WIZ_ZOOM_SKIPPED " (x1,33 passt nicht - uebersprungen)"
#define TXT_WIZ_SAVED "Gespeichert."
#define TXT_WIZ_SAVE_ERROR "Speicherfehler!"
#define TXT_WIZ_MODE_AFTER_REBOOT "Neuer HDMI-Modus nach Neustart (\"reboot\")."
#define TXT_WIZ_MODE_NEEDS_SAVE "Der HDMI-Modus aendert sich nur nach Speichern und Neustart."

// Border colours in the wizard (order: black, dark grey, grey, white, navy).
#define TXT_BORDER_BLACK "schwarz"
#define TXT_BORDER_DARK_GRAY "dunkelgrau"
#define TXT_BORDER_GRAY "grau"
#define TXT_BORDER_WHITE "weiss"
#define TXT_BORDER_NAVY "marineblau"

// ---- console commands ----
#define TXT_CMD_DRIVER_UNKNOWN "Fehler: unbekannter Controller (siehe \"drivers\")"
#define TXT_CMD_SCALE_NOW "OK, Skalierung auf dem Bildschirm: %u"
#define TXT_CMD_SCALE_TOO_BIG " (groesser passt nicht - im Hochformat hilft \"rot 90\")"
#define TXT_CMD_ASPECT "OK, 16:9-Korrektur %s, Skalierung auf dem Bildschirm: %u\n"
#define TXT_CMD_ZOOM "OK, Zoom 1,33 %s, Skalierung auf dem Bildschirm: %u%s\n"
#define TXT_CMD_ZOOM_SKIPPED " (x1,33 passt nicht - uebersprungen, rot 90 versuchen)"
#define TXT_CMD_BACKLIGHT "OK (Helligkeit auf HDMI noch nicht unterstuetzt - nur Messung in \"status\")"
#define TXT_CMD_MODE "OK: %ux480 nach \"save\" und \"reboot\"\n"
#define TXT_CMD_SAVED "Gespeichert"
#define TXT_CMD_SAVE_ERROR "Speicherfehler"
#define TXT_CMD_TEST_START "Loopback-Test gestartet"
#define TXT_CMD_TEST_BUSY "Fehler: Test laeuft bereits oder Sender deaktiviert"
#define TXT_CMD_DEMO_START "Demo gestartet"
#define TXT_CMD_DEMO_ERROR "Fehler: falscher Controller oder Test laeuft bereits"
#define TXT_CMD_UNKNOWN "Unbekannter Befehl - \"help\""

// ---- status ----
#define TXT_STATUS_LCD "LCD: %s %s (%ux%u, Fenster %u,%u)%s, on=%d inv=%d, Befehle %lu\n"
#define TXT_STATUS_ROUND " rund"
#define TXT_STATUS_LED "LED: %u %% (gemessen %u %%%s)\n"
#define TXT_STATUS_LED_IGNORED ", ignoriert"
#define TXT_STATUS_SPI \
    "SPI: Bytes %lu, Befehle %lu, overruns %lu, rxStalls %lu, smRestarts %lu, Last %lu %% (max %lu %%), " \
    "max %lu KB/s\n"
#define TXT_STATUS_HDMI \
    "HDMI: %ux%u, Bilder %lu, Skalierung %u, rot %u, laengste Zeile %lu us seit letztem \"status\" (Periode 31,8 us)\n"
#define TXT_STATUS_CLOCK "Takt: %lu MHz, freier Heap %d B\n"

// ---- tests ([test] log) ----
#define TXT_TEST_FIX_WIRING "ENDE: Verbindungen pruefen"
#define TXT_TEST_NO_DRIVER "%s: FEHLER - kein Controller"
#define TXT_TEST_UNKNOWN_DRIVER "Unbekannter Controller: %s"
#define TXT_TEST_SUMMARY "ENDE: %d/%d OK"
#define TXT_TEST_SPI_FAILED "%s @ %lu MHz: FEHLER - SPI nicht gestartet"
#define TXT_TEST_RESULT \
    "%s %s @ %lu.%lu MHz: %s - falsche Pixel %lu/%lu, Drehung %lu/300, Bytes %lu/%lu, Display %s%s, " \
    "Senden %lu ms (mit Reset und Init)"
#define TXT_TEST_ERROR "FEHLER"
#define TXT_TEST_SCREEN_ON "ein"
#define TXT_TEST_SCREEN_OFF "AUS"
#define TXT_TEST_INVERTED " INVERTIERT"
#define TXT_TEST_FIRST_ERROR "  erster Fehler: %s"
#define TXT_TEST_PIXEL_ERROR "(%u,%u) ist %04X, erwartet %04X"
#define TXT_TEST_WIRES "Kabel:"
#define TXT_TEST_WIRE_MISSING "FEHLT"
#define TXT_TEST_WIRE_INVERTED "INVERTIERT"

#define TXT_DEMO_NO_DRIVER "FEHLER: kein Controller %s"
#define TXT_DEMO_START_FAILED "FEHLER: kein Speicher oder SPI nicht gestartet"
#define TXT_DEMO_BYTES "Bytes: gesendet %lu, empfangen %lu%s, Display %s, Ueberlaeufe %lu"
#define TXT_DEMO_BYTES_MATCH " (gleich)"
#define TXT_DEMO_BYTES_DIFF " (UNTERSCHIED)"
#define TXT_DEMO_END "ENDE Demo"
#define TXT_DEMO_RECTS_LOG "1. Rechtecke: %d in %lu ms"
#define TXT_DEMO_TEXTS_LOG "2. Texte in %lu ms"
#define TXT_DEMO_CLOCK_LOG "3. Uhr: %d Bilder in 5 s (%d.%d fps)"

// ---- demo texts on the LCD (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_LCD_RED "ROT"
#define TXT_LCD_GREEN "GRUEN"
#define TXT_LCD_BLUE "BLAU"
#define TXT_LCD_YELLOW "GELB"
#define TXT_LCD_PURPLE "VIOLETT"
#define TXT_LCD_ORANGE "ORANGE"
#define TXT_LCD_WHITE "WEISS"
#define TXT_LCD_SMALL_TEXT "KLEINER TEXT 5X7: 0123456789"
#define TXT_LCD_INVERTED "INVERTIERTE FARBEN"
#define TXT_LCD_CLOCK "UHR"
