#pragma once

// lang_es.h - Spanish texts.
// lang_es.h - teksty po hiszpansku.
// Include only through lang/Lang.h. Every language file must define the same TXT_ names.
// Dolaczac tylko przez lang/Lang.h. Kazdy plik jezykowy musi definiowac te same nazwy TXT_.

#define TXT_LANG_CODE "ES"

// ---- main.cpp ----
#define TXT_MAIN_SETTINGS_LOADED "[main] Ajustes leidos de la flash"
#define TXT_MAIN_SETTINGS_DEFAULT "[main] No hay ajustes guardados - valores por defecto (\"config\")"
#define TXT_MAIN_NO_HDMI_MEMORY "[main] Memoria insuficiente para HDMI"
#define TXT_MAIN_VLCD_FAILED "[main] Fallo al iniciar VirtualLcd"
#define TXT_MAIN_HDMI_STARTED "[main] HDMI %ux480, reloj %lu MHz\n"
#define TXT_MAIN_HDMI_FAILED "[main] HDMI no ha arrancado"
#define TXT_MAIN_CAPTURE_FAILED "[main] La captura SPI no ha arrancado"

// ---- VirtualLcd, FrameBuffer, Settings, Backlight, capture, hdmi ----
#define TXT_VLCD_DRIVER "[vlcd] Controlador %s, panel %s (ventana %u,%u en memoria %ux%u)\n"
#define TXT_VLCD_UNKNOWN_DRIVER "[vlcd] Controlador desconocido: %s\n"
#define TXT_VLCD_CORE1_TIMEOUT "[vlcd] El nucleo 1 no ha atendido la peticion"
#define TXT_FB_NO_MEMORY "[fb] Memoria insuficiente para un bufer de %u B\n"
#define TXT_SETTINGS_NO_FS "[settings] LittleFS no disponible"
#define TXT_LED_NOT_CHANNEL_B "[led] GP%d no es un canal B de PWM - elija un GPIO impar\n"
#define TXT_LED_PIN "[led] Pin LED: GP%d (PWM %u)\n"
#define TXT_CAPTURE_PINS_ORDER "[capture] MOSI, D/C, SCK, CS deben ser GPIO consecutivos"
#define TXT_CAPTURE_NO_SM "[capture] No hay maquina PIO libre"
#define TXT_CAPTURE_STARTED "[capture] PIO%u SM%u: MOSI=GP%d DC=GP%d SCK=GP%d CS=GP%d RST=GP%d, canal DMA %d\n"
#define TXT_HDMI_ZOOM_OFF "\n[hdmi] Zoom 1,33 desactivado - una linea tardo demasiado (la senal HDMI se cortaria)."

// ---- console: common ----
#define TXT_ON "si"
#define TXT_OFF "no"
#define TXT_NOW "  <- actual"
#define TXT_ROUND_SUFFIX " (redondo)"

// ---- console: help ----
#define TXT_HELP \
    "Comandos:\n" \
    "  config                      configuracion paso a paso (con guardado)\n" \
    "  show                        ajustes actuales\n" \
    "  status                      estado del emulador y de HDMI\n" \
    "  drivers                     lista de controladores y resoluciones\n" \
    "  driver NAME [RES]           p. ej. driver ST7789 135x240\n" \
    "  rot 0|90|180|270            rotacion de la imagen en HDMI\n" \
    "  scale 0..4                  0 = ajustar a la pantalla\n" \
    "  border RRGGBB               color del borde, p. ej. border 202020\n" \
    "  zoom on|off                 zoom 1,33 en ambos ejes (p. ej. 480x320 -> 640x426)\n" \
    "  aspect on|off               correccion 16:9 (comprime la imagen en horizontal a 3/4)\n" \
    "  backlight on|off            on = seguir el pin LED, off = siempre 100 %\n" \
    "  mode 640|720                modo HDMI (tras save y reinicio)\n" \
    "  save                        guardar ajustes en la flash\n" \
    "  pattern                     imagen de prueba del controlador actual\n" \
    "  test [DRV[/RES][@MHz]|all]  prueba de bucle (cables del emisor)\n" \
    "  demo [DRV [RES [MHz]]]      demo mediante el emisor SPI\n" \
    "  reboot                      reiniciar la placa\n"

#define TXT_CON_WELCOME "[console] \"help\" - lista de comandos, \"config\" - configuracion paso a paso"
#define TXT_CON_PROMPT_WIZARD "opcion> "

// ---- console: show (labels padded to the same width) ----
#define TXT_CFG_HEADER "------ Ajustes -----"
#define TXT_CFG_FOOTER "--------------------"
#define TXT_CFG_DRIVER "  Controlador LCD  : %s\n"
#define TXT_CFG_RESOLUTION "  Resolucion       : %s (%ux%u, ventana %u,%u%s)\n"
#define TXT_CFG_RESOLUTION_ROUND ", redondo"
#define TXT_CFG_ROTATION "  Rotacion         : %u\n"
#define TXT_CFG_SCALE "  Escala           : %u\n"
#define TXT_CFG_SCALE_FIT "  Escala           : ajustar a la pantalla"
#define TXT_CFG_BACKLIGHT "  Retroiluminacion : %s\n"
#define TXT_CFG_BACKLIGHT_IGNORED "ignorada (siempre 100 %)"
#define TXT_CFG_BACKLIGHT_PIN "desde el pin LED"
#define TXT_CFG_HDMI "  HDMI             : %ux480\n"
#define TXT_CFG_ZOOM "  Zoom             : %s\n"
#define TXT_CFG_ZOOM_ON "1,33 (ambos ejes)"
#define TXT_CFG_ASPECT "  Correccion 16:9  : %s\n"
#define TXT_CFG_ASPECT_ON "si (horizontal x3/4)"
#define TXT_CFG_BORDER "  Borde            : %06lX\n"

// ---- HDMI boot screen (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_SPLASH_TITLE "VIRTUAL LCD HDMI"
#define TXT_SPLASH_SUBTITLE "SPI TO HDMI"
#define TXT_SPLASH_LCD "LCD: %s %s%s"
#define TXT_SPLASH_ROUND " REDONDO"
#define TXT_SPLASH_ROT_SCALE "ROTACION: %u   ESCALA: %uX"
#define TXT_SPLASH_ROT_FIT "ROTACION: %u   ESCALA: AJUSTAR"
#define TXT_SPLASH_HDMI "HDMI: %uX480%s%s   LED: %s"
#define TXT_SPLASH_LED_IGNORED "IGNORADO"
#define TXT_SPLASH_LED_MEASURED "MEDIDO"
#define TXT_SPLASH_WAITING "ESPERANDO SENAL"
#define TXT_SPLASH_PINS "GPIO: MOSI-%d DC-%d SCK-%d CS-%d RST-%d"  // GPIO numbers from include/Config.h
#define TXT_SPLASH_PIN_LED " LED-%d"
#define TXT_SPLASH_NOT_SAVED "SIN AJUSTES GUARDADOS - ESCRIBA CONFIG"

// ---- button menu (font 5x7: A-Z 0-9 space : - . ! /; questions, save result: up to 26 chars, others up to 52) ----
#define TXT_MENU_TITLE "AJUSTES"
#define TXT_MENU_SUMMARY "RESUMEN"
#define TXT_MENU_DRIVER "CONTROLADOR LCD"
#define TXT_MENU_RESOLUTION "RESOLUCION"
#define TXT_MENU_ROTATION "ROTACION DE IMAGEN"
#define TXT_MENU_SCALE "ESCALA"
#define TXT_MENU_BACKLIGHT "RETROILUMINACION - LED"
#define TXT_MENU_MODE "MODO HDMI - AL REINICIAR"
#define TXT_MENU_ZOOM "ZOOM 1.33"
#define TXT_MENU_ASPECT "CORRECCION 16:9"
#define TXT_MENU_BORDER "COLOR DEL BORDE"
#define TXT_MENU_FINISH "GUARDAR"
#define TXT_MENU_NOW " - AHORA"
#define TXT_MENU_ROUND " REDONDO"
#define TXT_MENU_SCALE_FIT "AJUSTAR A PANTALLA"
#define TXT_MENU_LED_IGNORE "IGNORAR - 100"
#define TXT_MENU_LED_MEASURE "MEDIR PIN LED"
#define TXT_MENU_ZOOM_NO "SIN ZOOM"
#define TXT_MENU_ZOOM_YES "X1.33"
#define TXT_MENU_ASPECT_NO "SIN CORRECCION"
#define TXT_MENU_ASPECT_YES "IMAGEN MENOR 3/4"
#define TXT_MENU_BORDER_BLACK "NEGRO"
#define TXT_MENU_BORDER_DARK_GRAY "GRIS OSCURO"
#define TXT_MENU_BORDER_GRAY "GRIS"
#define TXT_MENU_BORDER_WHITE "BLANCO"
#define TXT_MENU_BORDER_NAVY "AZUL MARINO"
#define TXT_MENU_BORDER_CUSTOM "PROPIO %06lX"
#define TXT_MENU_BORDER_LINE "BORDE: %06lX"
#define TXT_MENU_SAVE_APPLY "GUARDAR Y APLICAR"
#define TXT_MENU_APPLY_ONLY "SOLO APLICAR"
#define TXT_MENU_CANCEL "CANCELAR"
#define TXT_MENU_HINT "ARRIBA/ABAJO: ELEGIR   OK: SEGUIR   OK 1 S: ATRAS"
#define TXT_MENU_HINT_FIRST "ARRIBA/ABAJO: ELEGIR   OK: SEGUIR   OK 1 S: SALIR"
#define TXT_MENU_OPEN_HINT "MANTENGA OK 1 S - AJUSTES"
#define TXT_MENU_SAVED "GUARDADO"
#define TXT_MENU_APPLIED "APLICADO"
#define TXT_MENU_CANCELLED "SIN CAMBIOS"
#define TXT_MENU_SAVE_ERROR "ERROR AL GUARDAR!"
#define TXT_MENU_DRIVER_ERROR "ERROR DE CONTROLADOR"
#define TXT_MENU_ZOOM_SKIPPED "EL ZOOM NO CABE - OMITIDO"
#define TXT_MENU_MODE_AFTER_REBOOT "NUEVO MODO HDMI AL REINICIAR"
#define TXT_MENU_MODE_NEEDS_SAVE "MODO HDMI: GUARDAR Y REINICIAR"

// ---- config wizard ----
#define TXT_WIZ_START "Configuracion - escriba un numero y Enter. Solo Enter = sin cambios, \"q\" = salir."
#define TXT_WIZ_DRIVER "\n[1/9] Controlador LCD:"
#define TXT_WIZ_RESOLUTION "\n[2/9] Resolucion %s:\n"
#define TXT_WIZ_ROTATION "\n[3/9] Rotacion de la imagen en HDMI:"
#define TXT_WIZ_SCALE "\n[4/9] Escala (si es demasiado grande se reduce a la que cabe):"
#define TXT_WIZ_SCALE_FIT "  1) ajustar a la pantalla%s\n"
#define TXT_WIZ_BACKLIGHT "\n[5/9] Retroiluminacion (pin LED de la pantalla):"
#define TXT_WIZ_BACKLIGHT_IGNORE "  1) ignorar - siempre 100 %%%s\n"
#define TXT_WIZ_BACKLIGHT_MEASURE "  2) medir el pin LED%s\n"
#define TXT_WIZ_MODE "\n[6/9] Modo HDMI (se aplica tras reiniciar):"
#define TXT_WIZ_ZOOM "\n[7/9] Zoom 1,33 en ambos ejes (p. ej. 480x320 -> 640x426):"
#define TXT_WIZ_ZOOM_NO "  1) sin zoom%s\n"
#define TXT_WIZ_ZOOM_YES "  2) zoom x1,33%s\n"
#define TXT_WIZ_ASPECT "\n[8/9] Correccion 16:9 (el monitor estira 4:3 a 16:9, los circulos salen como elipses):"
#define TXT_WIZ_ASPECT_NO "  1) sin correccion%s\n"
#define TXT_WIZ_ASPECT_YES "  2) correccion - imagen comprimida en horizontal a 3/4%s\n"
#define TXT_WIZ_BORDER "\n[9/9] Color del borde alrededor de la imagen (o escriba RRGGBB, p. ej. 102030):"
#define TXT_WIZ_SAVE_APPLY "  1) Guardar y aplicar"
#define TXT_WIZ_APPLY_ONLY "  2) Aplicar sin guardar (hasta reiniciar)"
#define TXT_WIZ_CANCEL "  3) Cancelar"
#define TXT_WIZ_ABORTED "Interrumpido - sin cambios."
#define TXT_WIZ_CANCELLED "Cancelado - sin cambios."
#define TXT_WIZ_INVALID "Opcion no valida - escriba un numero de la lista."
#define TXT_WIZ_DRIVER_ERROR "Error al cambiar el controlador"
#define TXT_WIZ_APPLIED "Aplicado, escala en pantalla: %u%s.\n"
#define TXT_WIZ_ZOOM_SKIPPED " (x1,33 no cabe - omitido)"
#define TXT_WIZ_SAVED "Guardado."
#define TXT_WIZ_SAVE_ERROR "Error al guardar!"
#define TXT_WIZ_MODE_AFTER_REBOOT "Nuevo modo HDMI tras reiniciar (\"reboot\")."
#define TXT_WIZ_MODE_NEEDS_SAVE "El modo HDMI solo cambia tras guardar y reiniciar."

// Border colours in the wizard (order: black, dark grey, grey, white, navy).
#define TXT_BORDER_BLACK "negro"
#define TXT_BORDER_DARK_GRAY "gris oscuro"
#define TXT_BORDER_GRAY "gris"
#define TXT_BORDER_WHITE "blanco"
#define TXT_BORDER_NAVY "azul marino"

// ---- console commands ----
#define TXT_CMD_DRIVER_UNKNOWN "Error: controlador desconocido (ver \"drivers\")"
#define TXT_CMD_SCALE_NOW "OK, escala en pantalla: %u"
#define TXT_CMD_SCALE_TOO_BIG " (una mayor no cabe - en vertical ayuda \"rot 90\")"
#define TXT_CMD_ASPECT "OK, correccion 16:9 %s, escala en pantalla: %u\n"
#define TXT_CMD_ZOOM "OK, zoom 1,33 %s, escala en pantalla: %u%s\n"
#define TXT_CMD_ZOOM_SKIPPED " (x1,33 no cabe - omitido, pruebe rot 90)"
#define TXT_CMD_BACKLIGHT "OK (el brillo en HDMI aun no se aplica - solo se mide en \"status\")"
#define TXT_CMD_MODE "OK: %ux480 tras \"save\" y \"reboot\"\n"
#define TXT_CMD_SAVED "Guardado"
#define TXT_CMD_SAVE_ERROR "Error al guardar"
#define TXT_CMD_TEST_START "Prueba de bucle iniciada"
#define TXT_CMD_TEST_BUSY "Error: ya hay una prueba en curso o el emisor esta desactivado"
#define TXT_CMD_DEMO_START "Demo iniciada"
#define TXT_CMD_DEMO_ERROR "Error: controlador incorrecto o ya hay una prueba en curso"
#define TXT_CMD_UNKNOWN "Comando desconocido - \"help\""

// ---- status ----
#define TXT_STATUS_LCD "LCD: %s %s (%ux%u, ventana %u,%u)%s, on=%d inv=%d, comandos %lu\n"
#define TXT_STATUS_ROUND " redondo"
#define TXT_STATUS_LED "LED: %u %% (medido %u %%%s)\n"
#define TXT_STATUS_LED_IGNORED ", ignorado"
#define TXT_STATUS_SPI \
    "SPI: bytes %lu, comandos %lu, overruns %lu, rxStalls %lu, smRestarts %lu, carga %lu %% (max %lu %%), " \
    "max %lu KB/s\n"
#define TXT_STATUS_HDMI \
    "HDMI: %ux%u, fotogramas %lu, escala %u, rot %u, linea mas larga %lu us desde el ultimo \"status\" (periodo 31,8 us)\n"
#define TXT_STATUS_CLOCK "Reloj: %lu MHz, heap libre %d B\n"

// ---- tests ([test] log) ----
#define TXT_TEST_FIX_WIRING "FIN: corrija las conexiones"
#define TXT_TEST_NO_DRIVER "%s: ERROR - no hay controlador"
#define TXT_TEST_UNKNOWN_DRIVER "Controlador desconocido: %s"
#define TXT_TEST_SUMMARY "FIN: %d/%d OK"
#define TXT_TEST_SPI_FAILED "%s @ %lu MHz: ERROR - el SPI no ha arrancado"
#define TXT_TEST_RESULT \
    "%s %s @ %lu.%lu MHz: %s - pixeles erroneos %lu/%lu, rotacion %lu/300, bytes %lu/%lu, pantalla %s%s, " \
    "envio %lu ms (con reset e init)"
#define TXT_TEST_ERROR "ERROR"
#define TXT_TEST_SCREEN_ON "enc."
#define TXT_TEST_SCREEN_OFF "APAG."
#define TXT_TEST_INVERTED " INVERTIDA"
#define TXT_TEST_FIRST_ERROR "  primer error: %s"
#define TXT_TEST_PIXEL_ERROR "(%u,%u) es %04X, deberia %04X"
#define TXT_TEST_WIRES "Cables:"
#define TXT_TEST_WIRE_MISSING "FALTA"
#define TXT_TEST_WIRE_INVERTED "INVERTIDO"

#define TXT_DEMO_NO_DRIVER "ERROR: no hay controlador %s"
#define TXT_DEMO_START_FAILED "ERROR: sin memoria o el SPI no ha arrancado"
#define TXT_DEMO_BYTES "Bytes: enviados %lu, recibidos %lu%s, pantalla %s, desbordamientos %lu"
#define TXT_DEMO_BYTES_MATCH " (coinciden)"
#define TXT_DEMO_BYTES_DIFF " (DIFERENCIA)"
#define TXT_DEMO_END "FIN de la demo"
#define TXT_DEMO_RECTS_LOG "1. rectangulos: %d en %lu ms"
#define TXT_DEMO_TEXTS_LOG "2. textos en %lu ms"
#define TXT_DEMO_CLOCK_LOG "3. reloj: %d fotogramas en 5 s (%d.%d fps)"

// ---- demo texts on the LCD (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_LCD_RED "ROJO"
#define TXT_LCD_GREEN "VERDE"
#define TXT_LCD_BLUE "AZUL"
#define TXT_LCD_YELLOW "AMARILLO"
#define TXT_LCD_PURPLE "VIOLETA"
#define TXT_LCD_ORANGE "NARANJA"
#define TXT_LCD_WHITE "BLANCO"
#define TXT_LCD_SMALL_TEXT "TEXTO PEQUENO 5X7: 0123456789"
#define TXT_LCD_INVERTED "COLORES INVERTIDOS"
#define TXT_LCD_CLOCK "RELOJ"
