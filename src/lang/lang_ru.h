#pragma once

// lang_ru.h - Russian texts.
// lang_ru.h - teksty po rosyjsku.
// Include only through lang/Lang.h. Every language file must define the same TXT_ names.
// Dolaczac tylko przez lang/Lang.h. Kazdy plik jezykowy musi definiowac te same nazwy TXT_.

#define TXT_LANG_CODE "RU"

// ---- main.cpp ----
#define TXT_MAIN_SETTINGS_LOADED "[main] Настройки прочитаны из flash"
#define TXT_MAIN_SETTINGS_DEFAULT "[main] Нет сохранённых настроек - по умолчанию (\"config\")"
#define TXT_MAIN_NO_HDMI_MEMORY "[main] Недостаточно памяти для HDMI"
#define TXT_MAIN_VLCD_FAILED "[main] Не удалось запустить VirtualLcd"
#define TXT_MAIN_HDMI_STARTED "[main] HDMI %ux480, частота %lu МГц\n"
#define TXT_MAIN_HDMI_FAILED "[main] HDMI не запустился"
#define TXT_MAIN_CAPTURE_FAILED "[main] Захват SPI не запустился"

// ---- VirtualLcd, FrameBuffer, Settings, Backlight, capture, hdmi ----
#define TXT_VLCD_DRIVER "[vlcd] Контроллер %s, панель %s (окно %u,%u в памяти %ux%u)\n"
#define TXT_VLCD_UNKNOWN_DRIVER "[vlcd] Неизвестный контроллер: %s\n"
#define TXT_VLCD_CORE1_TIMEOUT "[vlcd] Ядро 1 не выполнило запрос"
#define TXT_FB_NO_MEMORY "[fb] Недостаточно памяти для буфера %u Б\n"
#define TXT_SETTINGS_NO_FS "[settings] LittleFS недоступна"
#define TXT_LED_NOT_CHANNEL_B "[led] GP%d не канал B ШИМ - выберите нечётный GPIO\n"
#define TXT_LED_PIN "[led] Вывод LED: GP%d (ШИМ %u)\n"
#define TXT_CAPTURE_PINS_ORDER "[capture] MOSI, D/C, SCK, CS должны быть последовательными GPIO"
#define TXT_CAPTURE_NO_SM "[capture] Нет свободного автомата PIO"
#define TXT_CAPTURE_STARTED "[capture] PIO%u SM%u: MOSI=GP%d DC=GP%d SCK=GP%d CS=GP%d RST=GP%d, канал DMA %d\n"
#define TXT_HDMI_ZOOM_OFF "\n[hdmi] Увеличение 1,33 выключено - строка длилась слишком долго (сигнал HDMI срывался бы)."

// ---- console: common ----
#define TXT_ON "вкл."
#define TXT_OFF "выкл."
#define TXT_NOW "  <- сейчас"
#define TXT_ROUND_SUFFIX " (круглый)"

// ---- console: help ----
#define TXT_HELP \
    "Команды:\n" \
    "  config                      пошаговая настройка (с сохранением)\n" \
    "  show                        текущие настройки\n" \
    "  status                      состояние эмулятора и HDMI\n" \
    "  drivers                     список контроллеров и разрешений\n" \
    "  driver NAME [RES]           напр. driver ST7789 135x240\n" \
    "  rot 0|90|180|270            поворот изображения на HDMI\n" \
    "  scale 0..4                  0 = по размеру экрана\n" \
    "  border RRGGBB               цвет рамки, напр. border 202020\n" \
    "  zoom on|off                 увеличение 1,33 по обеим осям (напр. 480x320 -> 640x426)\n" \
    "  aspect on|off               коррекция пропорций 16:9 (сжимает по горизонтали до 3/4)\n" \
    "  backlight on|off            on = учитывать вывод LED, off = всегда 100 %\n" \
    "  mode 640|720                режим HDMI (после save и перезапуска)\n" \
    "  save                        сохранить настройки во flash\n" \
    "  pattern                     тестовое изображение текущего контроллера\n" \
    "  test [DRV[/RES][@MHz]|all]  петлевой тест (провода передатчика)\n" \
    "  demo [DRV [RES [MHz]]]      демо через передатчик SPI\n" \
    "  reboot                      перезапуск платы\n"

#define TXT_CON_WELCOME "[console] \"help\" - список команд, \"config\" - пошаговая настройка"
#define TXT_CON_PROMPT_WIZARD "выбор> "

// ---- console: show (labels padded to the same width) ----
#define TXT_CFG_HEADER "---- Настройки -----"
#define TXT_CFG_FOOTER "--------------------"
#define TXT_CFG_DRIVER "  Контроллер LCD : %s\n"
#define TXT_CFG_RESOLUTION "  Разрешение     : %s (%ux%u, окно %u,%u%s)\n"
#define TXT_CFG_RESOLUTION_ROUND ", круглый"
#define TXT_CFG_ROTATION "  Поворот        : %u\n"
#define TXT_CFG_SCALE "  Масштаб        : %u\n"
#define TXT_CFG_SCALE_FIT "  Масштаб        : по размеру экрана"
#define TXT_CFG_BACKLIGHT "  Подсветка      : %s\n"
#define TXT_CFG_BACKLIGHT_IGNORED "не учитывается (всегда 100 %)"
#define TXT_CFG_BACKLIGHT_PIN "с вывода LED"
#define TXT_CFG_HDMI "  HDMI           : %ux480\n"
#define TXT_CFG_ZOOM "  Увеличение     : %s\n"
#define TXT_CFG_ZOOM_ON "1,33 (обе оси)"
#define TXT_CFG_ASPECT "  Коррекция 16:9 : %s\n"
#define TXT_CFG_ASPECT_ON "вкл. (горизонталь x3/4)"
#define TXT_CFG_BORDER "  Рамка          : %06lX\n"

// ---- HDMI boot screen (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_SPLASH_TITLE "VIRTUAL LCD HDMI"
#define TXT_SPLASH_SUBTITLE "SPI TO HDMI"
#define TXT_SPLASH_LCD "LCD: %s %s%s"
#define TXT_SPLASH_ROUND " KRUGLYJ"
#define TXT_SPLASH_ROT_SCALE "POVOROT: %u   MASSHTAB: %uX"
#define TXT_SPLASH_ROT_FIT "POVOROT: %u   MASSHTAB: AVTO"
#define TXT_SPLASH_HDMI "HDMI: %uX480%s%s   LED: %s"
#define TXT_SPLASH_LED_IGNORED "NE UCHITYVAETSYA"
#define TXT_SPLASH_LED_MEASURED "IZMERYAETSYA"
#define TXT_SPLASH_WAITING "ZHDU SIGNAL"
#define TXT_SPLASH_PINS "GPIO: MOSI-%d DC-%d SCK-%d CS-%d RST-%d"  // GPIO numbers from include/Config.h
#define TXT_SPLASH_PIN_LED " LED-%d"
#define TXT_SPLASH_NOT_SAVED "NET SOHRANENNYH NASTROEK - VVEDITE CONFIG"

// ---- button menu (font 5x7: A-Z 0-9 space : - . ! /; questions, save result: up to 26 chars, others up to 52) ----
#define TXT_MENU_TITLE "NASTROJKI"
#define TXT_MENU_SUMMARY "ITOG"
#define TXT_MENU_DRIVER "KONTROLLER LCD"
#define TXT_MENU_RESOLUTION "RAZRESHENIE"
#define TXT_MENU_ROTATION "POVOROT"
#define TXT_MENU_SCALE "MASSHTAB"
#define TXT_MENU_BACKLIGHT "PODSVETKA - VYVOD LED"
#define TXT_MENU_MODE "REZHIM HDMI - PEREZAPUSK"
#define TXT_MENU_ZOOM "UVELICHENIE 1.33"
#define TXT_MENU_ASPECT "KORREKCIYA 16:9"
#define TXT_MENU_BORDER "CVET RAMKI"
#define TXT_MENU_FINISH "SOHRANIT"
#define TXT_MENU_NOW " - SEJCHAS"
#define TXT_MENU_ROUND " KRUGLYJ"
#define TXT_MENU_SCALE_FIT "PO EKRANU"
#define TXT_MENU_LED_IGNORE "NE UCHITYVAT"
#define TXT_MENU_LED_MEASURE "IZMERYAT LED"
#define TXT_MENU_ZOOM_NO "NE UVELICHIVAT"
#define TXT_MENU_ZOOM_YES "X1.33"
#define TXT_MENU_ASPECT_NO "BEZ KORREKCII"
#define TXT_MENU_ASPECT_YES "UZHE 3/4"
#define TXT_MENU_BORDER_BLACK "CHERNAYA"
#define TXT_MENU_BORDER_DARK_GRAY "TEMNO-SERAYA"
#define TXT_MENU_BORDER_GRAY "SERAYA"
#define TXT_MENU_BORDER_WHITE "BELAYA"
#define TXT_MENU_BORDER_NAVY "TEMNO-SINYAYA"
#define TXT_MENU_BORDER_CUSTOM "SVOJ %06lX"
#define TXT_MENU_BORDER_LINE "RAMKA: %06lX"
#define TXT_MENU_SAVE_APPLY "SOHRANIT I PRIMENIT"
#define TXT_MENU_APPLY_ONLY "TOLKO PRIMENIT"
#define TXT_MENU_CANCEL "OTMENA"
#define TXT_MENU_HINT "VVERH/VNIZ: VYBOR   OK: DALEE   OK 1 S: NAZAD"
#define TXT_MENU_HINT_FIRST "VVERH/VNIZ: VYBOR   OK: DALEE   OK 1 S: VYHOD"
#define TXT_MENU_OPEN_HINT "DERZHITE OK 1 S - NASTROJKI"
#define TXT_MENU_SAVED "SOHRANENO"
#define TXT_MENU_APPLIED "PRIMENENO"
#define TXT_MENU_CANCELLED "BEZ IZMENENIJ"
#define TXT_MENU_SAVE_ERROR "OSHIBKA SOHRANENIYA!"
#define TXT_MENU_DRIVER_ERROR "OSHIBKA KONTROLLERA"
#define TXT_MENU_ZOOM_SKIPPED "UVELICHENIE NE POMESHCHAETSYA - PROPUSK"
#define TXT_MENU_MODE_AFTER_REBOOT "NOVYJ REZHIM HDMI POSLE PEREZAPUSKA"
#define TXT_MENU_MODE_NEEDS_SAVE "REZHIM HDMI: SOHRANIT I PEREZAPUSTIT"

// ---- config wizard ----
#define TXT_WIZ_START "Настройка - введите номер и Enter. Только Enter = без изменений, \"q\" = выход."
#define TXT_WIZ_DRIVER "\n[1/9] Контроллер LCD:"
#define TXT_WIZ_RESOLUTION "\n[2/9] Разрешение %s:\n"
#define TXT_WIZ_ROTATION "\n[3/9] Поворот изображения на HDMI:"
#define TXT_WIZ_SCALE "\n[4/9] Масштаб (слишком большой уменьшается до помещающегося):"
#define TXT_WIZ_SCALE_FIT "  1) по размеру экрана%s\n"
#define TXT_WIZ_BACKLIGHT "\n[5/9] Подсветка (вывод LED дисплея):"
#define TXT_WIZ_BACKLIGHT_IGNORE "  1) не учитывать - всегда 100 %%%s\n"
#define TXT_WIZ_BACKLIGHT_MEASURE "  2) измерять вывод LED%s\n"
#define TXT_WIZ_MODE "\n[6/9] Режим HDMI (действует после перезапуска):"
#define TXT_WIZ_ZOOM "\n[7/9] Увеличение 1,33 по обеим осям (напр. 480x320 -> 640x426):"
#define TXT_WIZ_ZOOM_NO "  1) без увеличения%s\n"
#define TXT_WIZ_ZOOM_YES "  2) увеличение x1,33%s\n"
#define TXT_WIZ_ASPECT "\n[8/9] Коррекция пропорций 16:9 (монитор растягивает 4:3 до 16:9, круги становятся эллипсами):"
#define TXT_WIZ_ASPECT_NO "  1) без коррекции%s\n"
#define TXT_WIZ_ASPECT_YES "  2) коррекция - изображение сжато по горизонтали до 3/4%s\n"
#define TXT_WIZ_BORDER "\n[9/9] Цвет рамки вокруг изображения (или введите RRGGBB, напр. 102030):"
#define TXT_WIZ_SAVE_APPLY "  1) Сохранить и применить"
#define TXT_WIZ_APPLY_ONLY "  2) Применить без сохранения (до перезапуска)"
#define TXT_WIZ_CANCEL "  3) Отмена"
#define TXT_WIZ_ABORTED "Прервано - без изменений."
#define TXT_WIZ_CANCELLED "Отменено - без изменений."
#define TXT_WIZ_INVALID "Неверный выбор - введите номер из списка."
#define TXT_WIZ_DRIVER_ERROR "Ошибка смены контроллера"
#define TXT_WIZ_APPLIED "Применено, масштаб на экране: %u%s.\n"
#define TXT_WIZ_ZOOM_SKIPPED " (x1,33 не помещается - пропущено)"
#define TXT_WIZ_SAVED "Сохранено."
#define TXT_WIZ_SAVE_ERROR "Ошибка сохранения!"
#define TXT_WIZ_MODE_AFTER_REBOOT "Новый режим HDMI после перезапуска (\"reboot\")."
#define TXT_WIZ_MODE_NEEDS_SAVE "Режим HDMI меняется только после сохранения и перезапуска."

// Border colours in the wizard (order: black, dark grey, grey, white, navy).
#define TXT_BORDER_BLACK "чёрная"
#define TXT_BORDER_DARK_GRAY "тёмно-серая"
#define TXT_BORDER_GRAY "серая"
#define TXT_BORDER_WHITE "белая"
#define TXT_BORDER_NAVY "тёмно-синяя"

// ---- console commands ----
#define TXT_CMD_DRIVER_UNKNOWN "Ошибка: неизвестный контроллер (см. \"drivers\")"
#define TXT_CMD_SCALE_NOW "OK, масштаб на экране: %u"
#define TXT_CMD_SCALE_TOO_BIG " (больший не помещается - для портрета поможет \"rot 90\")"
#define TXT_CMD_ASPECT "OK, коррекция 16:9 %s, масштаб на экране: %u\n"
#define TXT_CMD_ZOOM "OK, увеличение 1,33 %s, масштаб на экране: %u%s\n"
#define TXT_CMD_ZOOM_SKIPPED " (x1,33 не помещается - пропущено, попробуйте rot 90)"
#define TXT_CMD_BACKLIGHT "OK (яркость на HDMI пока не поддерживается - только измерение в \"status\")"
#define TXT_CMD_MODE "OK: %ux480 после \"save\" и \"reboot\"\n"
#define TXT_CMD_SAVED "Сохранено"
#define TXT_CMD_SAVE_ERROR "Ошибка сохранения"
#define TXT_CMD_TEST_START "Петлевой тест запущен"
#define TXT_CMD_TEST_BUSY "Ошибка: тест уже идёт или передатчик выключен"
#define TXT_CMD_DEMO_START "Демо запущено"
#define TXT_CMD_DEMO_ERROR "Ошибка: неверный контроллер или тест уже идёт"
#define TXT_CMD_UNKNOWN "Неизвестная команда - \"help\""

// ---- status ----
#define TXT_STATUS_LCD "LCD: %s %s (%ux%u, окно %u,%u)%s, on=%d inv=%d, команд %lu\n"
#define TXT_STATUS_ROUND " круглый"
#define TXT_STATUS_LED "LED: %u %% (измерено %u %%%s)\n"
#define TXT_STATUS_LED_IGNORED ", не учитывается"
#define TXT_STATUS_SPI \
    "SPI: байт %lu, команд %lu, overruns %lu, rxStalls %lu, smRestarts %lu, загрузка %lu %% (макс %lu %%), " \
    "макс %lu КБ/с\n"
#define TXT_STATUS_HDMI \
    "HDMI: %ux%u, кадров %lu, масштаб %u, rot %u, самая длинная строка %lu мкс с последнего \"status\" (период 31,8 мкс)\n"
#define TXT_STATUS_CLOCK "Частота: %lu МГц, свободная куча %d Б\n"

// ---- tests ([test] log) ----
#define TXT_TEST_FIX_WIRING "КОНЕЦ: исправьте подключение"
#define TXT_TEST_NO_DRIVER "%s: ОШИБКА - нет контроллера"
#define TXT_TEST_UNKNOWN_DRIVER "Неизвестный контроллер: %s"
#define TXT_TEST_SUMMARY "КОНЕЦ: %d/%d OK"
#define TXT_TEST_SPI_FAILED "%s @ %lu МГц: ОШИБКА - SPI не запустился"
#define TXT_TEST_RESULT \
    "%s %s @ %lu.%lu МГц: %s - ошибочных пикселей %lu/%lu, поворот %lu/300, байт %lu/%lu, экран %s%s, " \
    "отправка %lu мс (со сбросом и init)"
#define TXT_TEST_ERROR "ОШИБКА"
#define TXT_TEST_SCREEN_ON "вкл."
#define TXT_TEST_SCREEN_OFF "ВЫКЛ."
#define TXT_TEST_INVERTED " ИНВЕРСИЯ"
#define TXT_TEST_FIRST_ERROR "  первая ошибка: %s"
#define TXT_TEST_PIXEL_ERROR "(%u,%u) = %04X, ожидалось %04X"
#define TXT_TEST_WIRES "Провода:"
#define TXT_TEST_WIRE_MISSING "НЕТ"
#define TXT_TEST_WIRE_INVERTED "ИНВЕРСИЯ"

#define TXT_DEMO_NO_DRIVER "ОШИБКА: нет контроллера %s"
#define TXT_DEMO_START_FAILED "ОШИБКА: нет памяти или SPI не запустился"
#define TXT_DEMO_BYTES "Байт: отправлено %lu, принято %lu%s, экран %s, переполнений %lu"
#define TXT_DEMO_BYTES_MATCH " (совпадает)"
#define TXT_DEMO_BYTES_DIFF " (РАЗНИЦА)"
#define TXT_DEMO_END "КОНЕЦ демо"
#define TXT_DEMO_RECTS_LOG "1. прямоугольники: %d за %lu мс"
#define TXT_DEMO_TEXTS_LOG "2. надписи за %lu мс"
#define TXT_DEMO_CLOCK_LOG "3. часы: %d кадров за 5 с (%d.%d fps)"

// ---- demo texts on the LCD (5x7 font: A-Z 0-9 space : - . ! /) ----
#define TXT_LCD_RED "KRASNYJ"
#define TXT_LCD_GREEN "ZELENYJ"
#define TXT_LCD_BLUE "SINIJ"
#define TXT_LCD_YELLOW "ZHELTYJ"
#define TXT_LCD_PURPLE "FIOLETOVYJ"
#define TXT_LCD_ORANGE "ORANZHEVYJ"
#define TXT_LCD_WHITE "BELYJ"
#define TXT_LCD_SMALL_TEXT "MELKIJ TEKST 5X7: 0123456789"
#define TXT_LCD_INVERTED "INVERSIYA TSVETOV"
#define TXT_LCD_CLOCK "CHASY"
