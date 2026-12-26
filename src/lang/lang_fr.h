#pragma once

// lang_fr.h - French texts.
// lang_fr.h - teksty po francusku.
// Include only through lang/Lang.h. Every language file must define the same TXT_ names.
// Dolaczac tylko przez lang/Lang.h. Kazdy plik jezykowy musi definiowac te same nazwy TXT_.

#define TXT_LANG_CODE "FR"

// ---- main.cpp ----
#define TXT_MAIN_SETTINGS_LOADED "[main] Reglages lus depuis la flash"
#define TXT_MAIN_SETTINGS_DEFAULT "[main] Aucun reglage enregistre - valeurs par defaut (\"config\")"
#define TXT_MAIN_NO_HDMI_MEMORY "[main] Memoire insuffisante pour le HDMI"
#define TXT_MAIN_VLCD_FAILED "[main] Echec du demarrage de VirtualLcd"
#define TXT_MAIN_HDMI_STARTED "[main] HDMI %ux480, horloge %lu MHz\n"
#define TXT_MAIN_HDMI_FAILED "[main] Le HDMI n'a pas demarre"
#define TXT_MAIN_CAPTURE_FAILED "[main] La capture SPI n'a pas demarre"

// ---- VirtualLcd, FrameBuffer, Settings, Backlight, capture, hdmi ----
#define TXT_VLCD_DRIVER "[vlcd] Controleur %s, panneau %s (fenetre %u,%u dans la memoire %ux%u)\n"
#define TXT_VLCD_UNKNOWN_DRIVER "[vlcd] Controleur inconnu : %s\n"
#define TXT_VLCD_CORE1_TIMEOUT "[vlcd] Le coeur 1 n'a pas traite la requete"
#define TXT_FB_NO_MEMORY "[fb] Memoire insuffisante pour un tampon de %u o\n"
#define TXT_SETTINGS_NO_FS "[settings] LittleFS indisponible"
#define TXT_LED_NOT_CHANNEL_B "[led] GP%d n'est pas un canal B PWM - choisir un GPIO impair\n"
#define TXT_LED_PIN "[led] Broche LED : GP%d (PWM %u)\n"
#define TXT_CAPTURE_PINS_ORDER "[capture] MOSI, D/C, SCK, CS doivent etre des GPIO consecutifs"
#define TXT_CAPTURE_NO_SM "[capture] Aucune machine PIO libre"
#define TXT_CAPTURE_STARTED "[capture] PIO%u SM%u : MOSI=GP%d DC=GP%d SCK=GP%d CS=GP%d RST=GP%d, canal DMA %d\n"
#define TXT_HDMI_ZOOM_OFF "\n[hdmi] Zoom 1,33 desactive - une ligne a dure trop longtemps (le signal HDMI decrocherait)."

// ---- console: common ----
#define TXT_ON "oui"
#define TXT_OFF "non"
#define TXT_NOW "  <- actuel"
#define TXT_ROUND_SUFFIX " (rond)"

// ---- console: help ----
#define TXT_HELP \
    "Commandes:\n" \
    "  config                      configuration pas a pas (avec enregistrement)\n" \
    "  show                        reglages actuels\n" \
    "  status                      etat de l'emulateur et du HDMI\n" \
    "  drivers                     liste des controleurs et resolutions\n" \
    "  driver NAME [RES]           ex. driver ST7789 135x240\n" \
    "  rot 0|90|180|270            rotation de l'image sur le HDMI\n" \
    "  scale 0..4                  0 = ajuster a l'ecran\n" \
    "  border RRGGBB               couleur de bordure, ex. border 202020\n" \
    "  zoom on|off                 zoom 1,33 sur les deux axes (ex. 480x320 -> 640x426)\n" \
    "  aspect on|off               correction 16:9 (comprime l'image a 3/4 en largeur)\n" \
    "  backlight on|off            on = suivre la broche LED, off = toujours 100 %\n" \
    "  mode 640|720                mode HDMI (apres save et redemarrage)\n" \
    "  save                        enregistrer les reglages en flash\n" \
    "  pattern                     mire du controleur actuel\n" \
    "  test [DRV[/RES][@MHz]|all]  test de bouclage (fils de l'emetteur)\n" \
    "  demo [DRV [RES [MHz]]]      demo via l'emetteur SPI\n" \
    "  reboot                      redemarrer la carte\n"

#define TXT_CON_WELCOME "[console] \"help\" - liste des commandes, \"config\" - configuration pas a pas"
#define TXT_CON_PROMPT_WIZARD "choix> "

// ---- console: show (labels padded to the same width) ----
#define TXT_CFG_HEADER "----- Reglages -----"
#define TXT_CFG_FOOTER "--------------------"
#define TXT_CFG_DRIVER "  Controleur LCD  : %s\n"
#define TXT_CFG_RESOLUTION "  Resolution      : %s (%ux%u, fenetre %u,%u%s)\n"
#define TXT_CFG_RESOLUTION_ROUND ", rond"
#define TXT_CFG_ROTATION "  Rotation        : %u\n"
#define TXT_CFG_SCALE "  Echelle         : %u\n"
#define TXT_CFG_SCALE_FIT "  Echelle         : ajuster a l'ecran"
#define TXT_CFG_BACKLIGHT "  Retroeclairage  : %s\n"
#define TXT_CFG_BACKLIGHT_IGNORED "ignore (toujours 100 %)"
#define TXT_CFG_BACKLIGHT_PIN "depuis la broche LED"
#define TXT_CFG_HDMI "  HDMI            : %ux480\n"
#define TXT_CFG_ZOOM "  Zoom            : %s\n"
#define TXT_CFG_ZOOM_ON "1,33 (deux axes)"
#define TXT_CFG_ASPECT "  Correction 16:9 : %s\n"
#define TXT_CFG_ASPECT_ON "oui (largeur x3/4)"
#define TXT_CFG_BORDER "  Bordure         : %06lX\n"

// ---- HDMI boot screen (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_SPLASH_TITLE "VIRTUAL LCD HDMI"
#define TXT_SPLASH_SUBTITLE "SPI TO HDMI"
#define TXT_SPLASH_LCD "LCD: %s %s%s"
#define TXT_SPLASH_ROUND " ROND"
#define TXT_SPLASH_ROT_SCALE "ROTATION: %u   ECHELLE: %uX"
#define TXT_SPLASH_ROT_FIT "ROTATION: %u   ECHELLE: AUTO"
#define TXT_SPLASH_HDMI "HDMI: %uX480%s%s   LED: %s"
#define TXT_SPLASH_LED_IGNORED "IGNOREE"
#define TXT_SPLASH_LED_MEASURED "MESUREE"
#define TXT_SPLASH_WAITING "ATTENTE DU SIGNAL"
#define TXT_SPLASH_PINS "GPIO: MOSI-%d DC-%d SCK-%d CS-%d RST-%d"  // GPIO numbers from include/Config.h
#define TXT_SPLASH_PIN_LED " LED-%d"
#define TXT_SPLASH_NOT_SAVED "AUCUN REGLAGE ENREGISTRE - TAPEZ CONFIG"

// ---- button menu (font 5x7: A-Z 0-9 space : - . ! /; questions, save result: up to 26 chars, others up to 52) ----
#define TXT_MENU_TITLE "REGLAGES"
#define TXT_MENU_SUMMARY "RESUME"
#define TXT_MENU_DRIVER "CONTROLEUR LCD"
#define TXT_MENU_RESOLUTION "RESOLUTION"
#define TXT_MENU_ROTATION "ROTATION DE L IMAGE"
#define TXT_MENU_SCALE "ECHELLE"
#define TXT_MENU_BACKLIGHT "RETROECLAIRAGE - LED"
#define TXT_MENU_MODE "MODE HDMI - AU REDEMARRAGE"
#define TXT_MENU_ZOOM "ZOOM 1.33"
#define TXT_MENU_ASPECT "CORRECTION 16:9"
#define TXT_MENU_BORDER "COULEUR DE BORDURE"
#define TXT_MENU_FINISH "ENREGISTRER"
#define TXT_MENU_NOW " - ACTUEL"
#define TXT_MENU_ROUND " ROND"
#define TXT_MENU_SCALE_FIT "AJUSTER A L ECRAN"
#define TXT_MENU_LED_IGNORE "IGNORER - 100"
#define TXT_MENU_LED_MEASURE "MESURER LA LED"
#define TXT_MENU_ZOOM_NO "SANS ZOOM"
#define TXT_MENU_ZOOM_YES "X1.33"
#define TXT_MENU_ASPECT_NO "SANS CORRECTION"
#define TXT_MENU_ASPECT_YES "IMAGE A 3/4"
#define TXT_MENU_BORDER_BLACK "NOIRE"
#define TXT_MENU_BORDER_DARK_GRAY "GRIS FONCE"
#define TXT_MENU_BORDER_GRAY "GRISE"
#define TXT_MENU_BORDER_WHITE "BLANCHE"
#define TXT_MENU_BORDER_NAVY "BLEU MARINE"
#define TXT_MENU_BORDER_CUSTOM "PERSO %06lX"
#define TXT_MENU_BORDER_LINE "BORDURE: %06lX"
#define TXT_MENU_SAVE_APPLY "ENREGISTRER ET APPLIQUER"
#define TXT_MENU_APPLY_ONLY "APPLIQUER SEULEMENT"
#define TXT_MENU_CANCEL "ANNULER"
#define TXT_MENU_HINT "HAUT/BAS: CHOIX   OK: SUIVANT   OK 1 S: RETOUR"
#define TXT_MENU_HINT_FIRST "HAUT/BAS: CHOIX   OK: SUIVANT   OK 1 S: QUITTER"
#define TXT_MENU_OPEN_HINT "TENIR OK 1 S - REGLAGES"
#define TXT_MENU_SAVED "ENREGISTRE"
#define TXT_MENU_APPLIED "APPLIQUE"
#define TXT_MENU_CANCELLED "AUCUN CHANGEMENT"
#define TXT_MENU_SAVE_ERROR "ERREUR D ENREGISTREMENT!"
#define TXT_MENU_DRIVER_ERROR "ERREUR DE CONTROLEUR"
#define TXT_MENU_ZOOM_SKIPPED "LE ZOOM NE TIENT PAS - IGNORE"
#define TXT_MENU_MODE_AFTER_REBOOT "NOUVEAU MODE HDMI AU REDEMARRAGE"
#define TXT_MENU_MODE_NEEDS_SAVE "MODE HDMI: ENREGISTRER PUIS REDEMARRER"

// ---- config wizard ----
#define TXT_WIZ_START "Configuration - tapez un numero et Entree. Entree seule = sans changement, \"q\" = quitter."
#define TXT_WIZ_DRIVER "\n[1/9] Controleur LCD :"
#define TXT_WIZ_RESOLUTION "\n[2/9] Resolution %s :\n"
#define TXT_WIZ_ROTATION "\n[3/9] Rotation de l'image sur le HDMI :"
#define TXT_WIZ_SCALE "\n[4/9] Echelle (trop grande, elle est reduite a celle qui tient) :"
#define TXT_WIZ_SCALE_FIT "  1) ajuster a l'ecran%s\n"
#define TXT_WIZ_BACKLIGHT "\n[5/9] Retroeclairage (broche LED de l'afficheur) :"
#define TXT_WIZ_BACKLIGHT_IGNORE "  1) ignorer - toujours 100 %%%s\n"
#define TXT_WIZ_BACKLIGHT_MEASURE "  2) mesurer la broche LED%s\n"
#define TXT_WIZ_MODE "\n[6/9] Mode HDMI (pris en compte apres redemarrage) :"
#define TXT_WIZ_ZOOM "\n[7/9] Zoom 1,33 sur les deux axes (ex. 480x320 -> 640x426) :"
#define TXT_WIZ_ZOOM_NO "  1) sans zoom%s\n"
#define TXT_WIZ_ZOOM_YES "  2) zoom x1,33%s\n"
#define TXT_WIZ_ASPECT "\n[8/9] Correction 16:9 (l'ecran etire le 4:3 en 16:9, les cercles deviennent des ellipses) :"
#define TXT_WIZ_ASPECT_NO "  1) sans correction%s\n"
#define TXT_WIZ_ASPECT_YES "  2) correction - image comprimee a 3/4 en largeur%s\n"
#define TXT_WIZ_BORDER "\n[9/9] Couleur de la bordure autour de l'image (ou tapez RRGGBB, ex. 102030) :"
#define TXT_WIZ_SAVE_APPLY "  1) Enregistrer et appliquer"
#define TXT_WIZ_APPLY_ONLY "  2) Appliquer sans enregistrer (jusqu'au redemarrage)"
#define TXT_WIZ_CANCEL "  3) Annuler"
#define TXT_WIZ_ABORTED "Interrompu - aucun changement."
#define TXT_WIZ_CANCELLED "Annule - aucun changement."
#define TXT_WIZ_INVALID "Choix invalide - tapez un numero de la liste."
#define TXT_WIZ_DRIVER_ERROR "Erreur de changement de controleur"
#define TXT_WIZ_APPLIED "Applique, echelle a l'ecran : %u%s.\n"
#define TXT_WIZ_ZOOM_SKIPPED " (x1,33 ne tient pas - ignore)"
#define TXT_WIZ_SAVED "Enregistre."
#define TXT_WIZ_SAVE_ERROR "Erreur d'enregistrement !"
#define TXT_WIZ_MODE_AFTER_REBOOT "Nouveau mode HDMI apres redemarrage (\"reboot\")."
#define TXT_WIZ_MODE_NEEDS_SAVE "Le mode HDMI ne change qu'apres enregistrement et redemarrage."

// Border colours in the wizard (order: black, dark grey, grey, white, navy).
#define TXT_BORDER_BLACK "noire"
#define TXT_BORDER_DARK_GRAY "gris fonce"
#define TXT_BORDER_GRAY "grise"
#define TXT_BORDER_WHITE "blanche"
#define TXT_BORDER_NAVY "bleu marine"

// ---- console commands ----
#define TXT_CMD_DRIVER_UNKNOWN "Erreur : controleur inconnu (voir \"drivers\")"
#define TXT_CMD_SCALE_NOW "OK, echelle a l'ecran : %u"
#define TXT_CMD_SCALE_TOO_BIG " (plus grande ne tient pas - en portrait essayez \"rot 90\")"
#define TXT_CMD_ASPECT "OK, correction 16:9 %s, echelle a l'ecran : %u\n"
#define TXT_CMD_ZOOM "OK, zoom 1,33 %s, echelle a l'ecran : %u%s\n"
#define TXT_CMD_ZOOM_SKIPPED " (x1,33 ne tient pas - ignore, essayez rot 90)"
#define TXT_CMD_BACKLIGHT "OK (luminosite sur le HDMI pas encore geree - seulement mesuree dans \"status\")"
#define TXT_CMD_MODE "OK : %ux480 apres \"save\" et \"reboot\"\n"
#define TXT_CMD_SAVED "Enregistre"
#define TXT_CMD_SAVE_ERROR "Erreur d'enregistrement"
#define TXT_CMD_TEST_START "Test de bouclage demarre"
#define TXT_CMD_TEST_BUSY "Erreur : un test est deja en cours ou l'emetteur est desactive"
#define TXT_CMD_DEMO_START "Demo demarree"
#define TXT_CMD_DEMO_ERROR "Erreur : mauvais controleur ou test deja en cours"
#define TXT_CMD_UNKNOWN "Commande inconnue - \"help\""

// ---- status ----
#define TXT_STATUS_LCD "LCD : %s %s (%ux%u, fenetre %u,%u)%s, on=%d inv=%d, commandes %lu\n"
#define TXT_STATUS_ROUND " rond"
#define TXT_STATUS_LED "LED : %u %% (mesure %u %%%s)\n"
#define TXT_STATUS_LED_IGNORED ", ignore"
#define TXT_STATUS_SPI \
    "SPI : octets %lu, commandes %lu, overruns %lu, rxStalls %lu, smRestarts %lu, charge %lu %% (max %lu %%), " \
    "max %lu Ko/s\n"
#define TXT_STATUS_HDMI \
    "HDMI : %ux%u, images %lu, echelle %u, rot %u, ligne la plus longue %lu us depuis le dernier \"status\" (periode 31,8 us)\n"
#define TXT_STATUS_CLOCK "Horloge : %lu MHz, tas libre %d o\n"

// ---- tests ([test] log) ----
#define TXT_TEST_FIX_WIRING "FIN : corrigez les connexions"
#define TXT_TEST_NO_DRIVER "%s : ERREUR - pas de controleur"
#define TXT_TEST_UNKNOWN_DRIVER "Controleur inconnu : %s"
#define TXT_TEST_SUMMARY "FIN : %d/%d OK"
#define TXT_TEST_SPI_FAILED "%s @ %lu MHz : ERREUR - le SPI n'a pas demarre"
#define TXT_TEST_RESULT \
    "%s %s @ %lu.%lu MHz : %s - pixels faux %lu/%lu, rotation %lu/300, octets %lu/%lu, ecran %s%s, " \
    "envoi %lu ms (avec reset et init)"
#define TXT_TEST_ERROR "ERREUR"
#define TXT_TEST_SCREEN_ON "allume"
#define TXT_TEST_SCREEN_OFF "ETEINT"
#define TXT_TEST_INVERTED " INVERSE"
#define TXT_TEST_FIRST_ERROR "  premiere erreur : %s"
#define TXT_TEST_PIXEL_ERROR "(%u,%u) vaut %04X, attendu %04X"
#define TXT_TEST_WIRES "Fils :"
#define TXT_TEST_WIRE_MISSING "ABSENT"
#define TXT_TEST_WIRE_INVERTED "INVERSE"

#define TXT_DEMO_NO_DRIVER "ERREUR : pas de controleur %s"
#define TXT_DEMO_START_FAILED "ERREUR : memoire insuffisante ou le SPI n'a pas demarre"
#define TXT_DEMO_BYTES "Octets : envoyes %lu, recus %lu%s, ecran %s, debordements %lu"
#define TXT_DEMO_BYTES_MATCH " (identiques)"
#define TXT_DEMO_BYTES_DIFF " (DIFFERENCE)"
#define TXT_DEMO_END "FIN de la demo"
#define TXT_DEMO_RECTS_LOG "1. rectangles : %d en %lu ms"
#define TXT_DEMO_TEXTS_LOG "2. textes en %lu ms"
#define TXT_DEMO_CLOCK_LOG "3. horloge : %d images en 5 s (%d.%d fps)"

// ---- demo texts on the LCD (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_LCD_RED "ROUGE"
#define TXT_LCD_GREEN "VERT"
#define TXT_LCD_BLUE "BLEU"
#define TXT_LCD_YELLOW "JAUNE"
#define TXT_LCD_PURPLE "VIOLET"
#define TXT_LCD_ORANGE "ORANGE"
#define TXT_LCD_WHITE "BLANC"
#define TXT_LCD_SMALL_TEXT "PETIT TEXTE 5X7: 0123456789"
#define TXT_LCD_INVERTED "COULEURS INVERSEES"
#define TXT_LCD_CLOCK "HORLOGE"
