#pragma once

// lang_en.h - English texts.
// lang_en.h - teksty po angielsku.
// Include only through lang/Lang.h. Every language file must define the same TXT_ names.
// Dolaczac tylko przez lang/Lang.h. Kazdy plik jezykowy musi definiowac te same nazwy TXT_.

#define TXT_LANG_CODE "EN"

// ---- main.cpp ----
#define TXT_MAIN_SETTINGS_LOADED "[main] Settings loaded from flash"
#define TXT_MAIN_SETTINGS_DEFAULT "[main] No saved settings - using defaults (\"config\")"
#define TXT_MAIN_NO_HDMI_MEMORY "[main] Not enough memory for HDMI"
#define TXT_MAIN_VLCD_FAILED "[main] VirtualLcd start failed"
#define TXT_MAIN_HDMI_STARTED "[main] HDMI %ux480, clock %lu MHz\n"  // width, MHz
#define TXT_MAIN_HDMI_FAILED "[main] HDMI did not start"
#define TXT_MAIN_CAPTURE_FAILED "[main] SPI capture did not start"

// ---- VirtualLcd, FrameBuffer, Settings, Backlight, capture, hdmi ----
#define TXT_VLCD_DRIVER "[vlcd] Controller %s, panel %s (window %u,%u in %ux%u memory)\n"
#define TXT_VLCD_UNKNOWN_DRIVER "[vlcd] Unknown controller: %s\n"
#define TXT_VLCD_CORE1_TIMEOUT "[vlcd] Core 1 did not handle the request"
#define TXT_FB_NO_MEMORY "[fb] Not enough memory for a %u B buffer\n"
#define TXT_SETTINGS_NO_FS "[settings] LittleFS not available"
#define TXT_LED_NOT_CHANNEL_B "[led] GP%d is not a PWM channel B - choose an odd GPIO\n"
#define TXT_LED_PIN "[led] LED pin: GP%d (PWM %u)\n"
#define TXT_CAPTURE_PINS_ORDER "[capture] MOSI, D/C, SCK, CS must be consecutive GPIOs"
#define TXT_CAPTURE_NO_SM "[capture] No free PIO state machine"
#define TXT_CAPTURE_STARTED "[capture] PIO%u SM%u: MOSI=GP%d DC=GP%d SCK=GP%d CS=GP%d RST=GP%d, DMA channel %d\n"
#define TXT_HDMI_ZOOM_OFF "\n[hdmi] 1.33 zoom turned off - a line took too long (the HDMI signal would drop)."

// ---- console: common ----
#define TXT_ON "on"
#define TXT_OFF "off"
#define TXT_NOW "  <- current"
#define TXT_ROUND_SUFFIX " (round)"

// ---- console: help ----
#define TXT_HELP                                                                          \
    "Commands:\n"                                                                         \
    "  config                      step-by-step setup (with saving)\n"                    \
    "  show                        current settings\n"                                    \
    "  status                      emulator and HDMI status\n"                            \
    "  drivers                     list of controllers and resolutions\n"                 \
    "  driver NAME [RES]           e.g. driver ST7789 135x240\n"                          \
    "  rot 0|90|180|270            image rotation on HDMI\n"                              \
    "  scale 0..4                  0 = fit to screen\n"                                   \
    "  border RRGGBB               border colour, e.g. border 202020\n"                   \
    "  zoom on|off                 1.33 zoom in both axes (e.g. 480x320 -> 640x426)\n"    \
    "  aspect on|off               16:9 aspect correction (squeezes the image horizontally to 3/4)\n" \
    "  backlight on|off            on = follow the LED pin, off = always 100 %\n"         \
    "  mode 640|720                HDMI mode (after save and restart)\n"                  \
    "  save                        save settings to flash\n"                              \
    "  pattern                     test pattern of the current controller\n"              \
    "  test [DRV[/RES][@MHz]|all]  loopback test (sender wires)\n"                        \
    "  demo [DRV [RES [MHz]]]      demo through the SPI sender\n"                         \
    "  reboot                      restart the board\n"

#define TXT_CON_WELCOME "[console] \"help\" - list of commands, \"config\" - step-by-step setup"
#define TXT_CON_PROMPT_WIZARD "choice> "

// ---- console: show (labels padded to the same width) ----
#define TXT_CFG_HEADER "----- Settings -----"
#define TXT_CFG_FOOTER "--------------------"
#define TXT_CFG_DRIVER "  LCD driver    : %s\n"
#define TXT_CFG_RESOLUTION "  Resolution    : %s (%ux%u, window %u,%u%s)\n"
#define TXT_CFG_RESOLUTION_ROUND ", round"
#define TXT_CFG_ROTATION "  Rotation      : %u\n"
#define TXT_CFG_SCALE "  Scale         : %u\n"
#define TXT_CFG_SCALE_FIT "  Scale         : fit to screen"
#define TXT_CFG_BACKLIGHT "  Backlight     : %s\n"
#define TXT_CFG_BACKLIGHT_IGNORED "ignored (always 100 %)"
#define TXT_CFG_BACKLIGHT_PIN "from the LED pin"
#define TXT_CFG_HDMI "  HDMI          : %ux480\n"
#define TXT_CFG_ZOOM "  Zoom          : %s\n"
#define TXT_CFG_ZOOM_ON "1.33 (both axes)"
#define TXT_CFG_ASPECT "  16:9 fix      : %s\n"
#define TXT_CFG_ASPECT_ON "on (horizontal x3/4)"
#define TXT_CFG_BORDER "  Border        : %06lX\n"

// ---- HDMI boot screen (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_SPLASH_TITLE "VIRTUAL LCD HDMI"
#define TXT_SPLASH_SUBTITLE "SPI TO HDMI"
#define TXT_SPLASH_LCD "LCD: %s %s%s"
#define TXT_SPLASH_ROUND " ROUND"
#define TXT_SPLASH_ROT_SCALE "ROTATION: %u   SCALE: %uX"
#define TXT_SPLASH_ROT_FIT "ROTATION: %u   SCALE: FIT"
#define TXT_SPLASH_HDMI "HDMI: %uX480%s%s   LED: %s"
#define TXT_SPLASH_LED_IGNORED "IGNORED"
#define TXT_SPLASH_LED_MEASURED "MEASURED"
#define TXT_SPLASH_WAITING "WAITING FOR SIGNAL"
#define TXT_SPLASH_PINS "GPIO: MOSI-%d DC-%d SCK-%d CS-%d RST-%d"  // GPIO numbers from include/Config.h
#define TXT_SPLASH_PIN_LED " LED-%d"
#define TXT_SPLASH_NOT_SAVED "NO SAVED SETTINGS - TYPE CONFIG"

// ---- button menu (font 5x7: A-Z 0-9 space : - . ! /; questions, save result: up to 26 chars, others up to 52) ----
#define TXT_MENU_TITLE "SETTINGS"
#define TXT_MENU_SUMMARY "SUMMARY"
#define TXT_MENU_DRIVER "LCD CONTROLLER"
#define TXT_MENU_RESOLUTION "RESOLUTION"
#define TXT_MENU_ROTATION "IMAGE ROTATION"
#define TXT_MENU_SCALE "SCALE"
#define TXT_MENU_BACKLIGHT "BACKLIGHT - LED PIN"
#define TXT_MENU_MODE "HDMI MODE - AFTER RESTART"
#define TXT_MENU_ZOOM "ZOOM 1.33"
#define TXT_MENU_ASPECT "16:9 CORRECTION"
#define TXT_MENU_BORDER "BORDER COLOUR"
#define TXT_MENU_FINISH "SAVE"
#define TXT_MENU_NOW " - NOW"
#define TXT_MENU_ROUND " ROUND"
#define TXT_MENU_SCALE_FIT "FIT TO SCREEN"
#define TXT_MENU_LED_IGNORE "IGNORE - 100"
#define TXT_MENU_LED_MEASURE "MEASURE LED PIN"
#define TXT_MENU_ZOOM_NO "NO ZOOM"
#define TXT_MENU_ZOOM_YES "X1.33"
#define TXT_MENU_ASPECT_NO "NO CORRECTION"
#define TXT_MENU_ASPECT_YES "NARROWER IMAGE 3/4"
#define TXT_MENU_BORDER_BLACK "BLACK"
#define TXT_MENU_BORDER_DARK_GRAY "DARK GREY"
#define TXT_MENU_BORDER_GRAY "GREY"
#define TXT_MENU_BORDER_WHITE "WHITE"
#define TXT_MENU_BORDER_NAVY "NAVY"
#define TXT_MENU_BORDER_CUSTOM "CUSTOM %06lX"
#define TXT_MENU_BORDER_LINE "BORDER: %06lX"
#define TXT_MENU_SAVE_APPLY "SAVE AND APPLY"
#define TXT_MENU_APPLY_ONLY "APPLY ONLY"
#define TXT_MENU_CANCEL "CANCEL"
#define TXT_MENU_HINT "UP/DOWN: SELECT   OK: NEXT   OK 1 S: BACK"
#define TXT_MENU_HINT_FIRST "UP/DOWN: SELECT   OK: NEXT   OK 1 S: EXIT"
#define TXT_MENU_OPEN_HINT "HOLD OK 1 S - SETTINGS"
#define TXT_MENU_SAVED "SAVED"
#define TXT_MENU_APPLIED "APPLIED"
#define TXT_MENU_CANCELLED "NO CHANGES"
#define TXT_MENU_SAVE_ERROR "SAVE ERROR!"
#define TXT_MENU_DRIVER_ERROR "CONTROLLER CHANGE FAILED"
#define TXT_MENU_ZOOM_SKIPPED "ZOOM DOES NOT FIT - SKIPPED"
#define TXT_MENU_MODE_AFTER_REBOOT "NEW HDMI MODE AFTER RESTART"
#define TXT_MENU_MODE_NEEDS_SAVE "HDMI MODE CHANGES AFTER SAVING AND RESTART"

// ---- config wizard ----
#define TXT_WIZ_START "Setup - type a number and Enter. Enter alone = no change, \"q\" = quit."
#define TXT_WIZ_DRIVER "\n[1/9] LCD controller:"
#define TXT_WIZ_RESOLUTION "\n[2/9] %s resolution:\n"
#define TXT_WIZ_ROTATION "\n[3/9] Image rotation on HDMI:"
#define TXT_WIZ_SCALE "\n[4/9] Scale (too large is reduced to one that fits):"
#define TXT_WIZ_SCALE_FIT "  1) fit to screen%s\n"
#define TXT_WIZ_BACKLIGHT "\n[5/9] Backlight (display LED pin):"
#define TXT_WIZ_BACKLIGHT_IGNORE "  1) ignore - always 100 %%%s\n"
#define TXT_WIZ_BACKLIGHT_MEASURE "  2) measure the LED pin%s\n"
#define TXT_WIZ_MODE "\n[6/9] HDMI mode (takes effect after restart):"
#define TXT_WIZ_ZOOM "\n[7/9] 1.33 zoom in both axes (e.g. 480x320 -> 640x426):"
#define TXT_WIZ_ZOOM_NO "  1) no zoom%s\n"
#define TXT_WIZ_ZOOM_YES "  2) zoom x1.33%s\n"
#define TXT_WIZ_ASPECT "\n[8/9] 16:9 aspect correction (the monitor stretches 4:3 to 16:9, circles become ellipses):"
#define TXT_WIZ_ASPECT_NO "  1) no correction%s\n"
#define TXT_WIZ_ASPECT_YES "  2) correction - image squeezed horizontally to 3/4%s\n"
#define TXT_WIZ_BORDER "\n[9/9] Border colour around the image (or type RRGGBB, e.g. 102030):"
#define TXT_WIZ_SAVE_APPLY "  1) Save and apply"
#define TXT_WIZ_APPLY_ONLY "  2) Apply without saving (until restart)"
#define TXT_WIZ_CANCEL "  3) Cancel"
#define TXT_WIZ_ABORTED "Aborted - no changes."
#define TXT_WIZ_CANCELLED "Cancelled - no changes."
#define TXT_WIZ_INVALID "Invalid choice - type a number from the list."
#define TXT_WIZ_DRIVER_ERROR "Controller change failed"
#define TXT_WIZ_APPLIED "Applied, on-screen scale: %u%s.\n"
#define TXT_WIZ_ZOOM_SKIPPED " (x1.33 does not fit - skipped)"
#define TXT_WIZ_SAVED "Saved."
#define TXT_WIZ_SAVE_ERROR "Save error!"
#define TXT_WIZ_MODE_AFTER_REBOOT "New HDMI mode after restart (\"reboot\")."
#define TXT_WIZ_MODE_NEEDS_SAVE "The HDMI mode changes only after saving and restarting."

// Border colours in the wizard (order: black, dark grey, grey, white, navy).
#define TXT_BORDER_BLACK "black"
#define TXT_BORDER_DARK_GRAY "dark grey"
#define TXT_BORDER_GRAY "grey"
#define TXT_BORDER_WHITE "white"
#define TXT_BORDER_NAVY "navy"

// ---- console commands ----
#define TXT_CMD_DRIVER_UNKNOWN "Error: unknown controller (see \"drivers\")"
#define TXT_CMD_SCALE_NOW "OK, on-screen scale: %u"
#define TXT_CMD_SCALE_TOO_BIG " (larger does not fit - for portrait try \"rot 90\")"
#define TXT_CMD_ASPECT "OK, 16:9 correction %s, on-screen scale: %u\n"
#define TXT_CMD_ZOOM "OK, 1.33 zoom %s, on-screen scale: %u%s\n"
#define TXT_CMD_ZOOM_SKIPPED " (x1.33 does not fit - skipped, try rot 90)"
#define TXT_CMD_BACKLIGHT "OK (brightness on HDMI not supported yet - only measured in \"status\")"
#define TXT_CMD_MODE "OK: %ux480 after \"save\" and \"reboot\"\n"
#define TXT_CMD_SAVED "Saved"
#define TXT_CMD_SAVE_ERROR "Save error"
#define TXT_CMD_TEST_START "Loopback test started"
#define TXT_CMD_TEST_BUSY "Error: a test is already running or the sender is disabled"
#define TXT_CMD_DEMO_START "Demo started"
#define TXT_CMD_DEMO_ERROR "Error: wrong controller or a test is already running"
#define TXT_CMD_UNKNOWN "Unknown command - \"help\""

// ---- status ----
#define TXT_STATUS_LCD "LCD: %s %s (%ux%u, window %u,%u)%s, on=%d inv=%d, commands %lu\n"
#define TXT_STATUS_ROUND " round"
#define TXT_STATUS_LED "LED: %u %% (measured %u %%%s)\n"
#define TXT_STATUS_LED_IGNORED ", ignored"
#define TXT_STATUS_SPI                                                                                  \
    "SPI: bytes %lu, commands %lu, overruns %lu, rxStalls %lu, smRestarts %lu, load %lu %% (max %lu %%), " \
    "max %lu KB/s\n"
#define TXT_STATUS_HDMI \
    "HDMI: %ux%u, frames %lu, scale %u, rot %u, longest line %lu us since last \"status\" (period 31.8 us)\n"
#define TXT_STATUS_CLOCK "Clock: %lu MHz, free heap %d B\n"

// ---- tests ([test] log) ----
#define TXT_TEST_FIX_WIRING "END: fix the wiring"
#define TXT_TEST_NO_DRIVER "%s: ERROR - no controller"
#define TXT_TEST_UNKNOWN_DRIVER "Unknown controller: %s"
#define TXT_TEST_SUMMARY "END: %d/%d OK"
#define TXT_TEST_SPI_FAILED "%s @ %lu MHz: ERROR - SPI did not start"
#define TXT_TEST_RESULT                                                                        \
    "%s %s @ %lu.%lu MHz: %s - bad pixels %lu/%lu, rotation %lu/300, bytes %lu/%lu, display %s%s, " \
    "sending %lu ms (with reset and init)"
#define TXT_TEST_ERROR "ERROR"
#define TXT_TEST_SCREEN_ON "on"
#define TXT_TEST_SCREEN_OFF "OFF"
#define TXT_TEST_INVERTED " INVERTED"
#define TXT_TEST_FIRST_ERROR "  first error: %s"
#define TXT_TEST_PIXEL_ERROR "(%u,%u) is %04X, expected %04X"
#define TXT_TEST_WIRES "Wires:"
#define TXT_TEST_WIRE_MISSING "MISSING"
#define TXT_TEST_WIRE_INVERTED "INVERTED"

#define TXT_DEMO_NO_DRIVER "ERROR: no controller %s"
#define TXT_DEMO_START_FAILED "ERROR: out of memory or SPI did not start"
#define TXT_DEMO_BYTES "Bytes: sent %lu, received %lu%s, display %s, overruns %lu"
#define TXT_DEMO_BYTES_MATCH " (match)"
#define TXT_DEMO_BYTES_DIFF " (DIFFERENCE)"
#define TXT_DEMO_END "END of demo"
#define TXT_DEMO_RECTS_LOG "1. rectangles: %d in %lu ms"
#define TXT_DEMO_TEXTS_LOG "2. texts in %lu ms"
#define TXT_DEMO_CLOCK_LOG "3. clock: %d frames in 5 s (%d.%d fps)"

// ---- demo texts on the LCD (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_LCD_RED "RED"
#define TXT_LCD_GREEN "GREEN"
#define TXT_LCD_BLUE "BLUE"
#define TXT_LCD_YELLOW "YELLOW"
#define TXT_LCD_PURPLE "PURPLE"
#define TXT_LCD_ORANGE "ORANGE"
#define TXT_LCD_WHITE "WHITE"
#define TXT_LCD_SMALL_TEXT "SMALL TEXT 5X7: 0123456789"
#define TXT_LCD_INVERTED "INVERTED COLOURS"
#define TXT_LCD_CLOCK "CLOCK"
