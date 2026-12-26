# VirtualLcd HDMI – opis plików źródłowych

[English](SOURCE.MD) · **Polski** · powrót do [README](../README.pl.md)

## Przepływ danych

```
SPI (GPIO 26–29) ──PIO──► pierścień DMA 32 KB ──► PioSpiCapture::poll (rdzeń 1)
                                                    │ onCommand / onData / onReset
                                                    ▼
                                       VirtualLcd (SpiSink) ──► LcdDriver (MipiDcsDriver…)
                                                                    │ zapis pikseli
                                                                    ▼
                                                               FrameBuffer (RGB565, SRAM)
                                                                    │ odczyt w każdej linii
                                                                    ▼
                              HSTX ◄── DMA ◄── HdmiOutput drawLine (przerwanie, rdzeń 0)
```

Rdzeń 0: `setup()/loop()` – przerwanie linii HDMI, konsola, pomiar LED, testy.
Rdzeń 1: `setup1()/loop1()` – tylko przechwytywanie i dekodowanie SPI.

## `include/Config.h`, `src/PinCheck.h` – ustawienia kompilacji

`Config.h` zawiera wszystko, co wybiera się przed kompilacją: `VLCD_LANGUAGE`, `VLCD_BUTTONS` (włącznik menu),
a w przestrzeni `Config` piny: `kButton…`, `kPin…` (wejścia emulatora, LED), `kTest…` (nadajnik autotestu).
`PinCheck.h` (dołączany w `main.cpp`) sprawdza je przez `static_assert`: kolejne piny SPI, nieparzysty pin LED,
piny przycisków istniejące, wolne i różne.

## `include/Version.h` – numer wersji, adres repozytorium

`VLCD_VERSION` (SemVer, tylko cyfry i kropki) – jedyne miejsce z numerem. `SerialConsole` pokazuje go na ekranie
startowym, w powitaniu i w `status`. Zmienia się go przy wydaniu razem z
[CHANGELOG.PL.md](../CHANGELOG.PL.md) i [CHANGELOG.md](../CHANGELOG.md).
`VLCD_REPO_URL` – adres repozytorium na dole ekranu startowego, taki sam w każdym języku.

## `src/main.cpp`

Punkt startowy (arduino-pico). Bierze piny z `include/Config.h` (`kPins`, `kLoopbackPins`) i zawiera obiekty
globalne (`VirtualLcd`, `SerialConsole`, `ButtonMenu`, `LcdSettings`, `HdmiSettings`).

| Funkcja | Rdzeń | Co robi |
|---|---|---|
| `setup()` | 0 | otwiera USB, wczytuje ustawienia z flasha, tworzy obiekt HDMI **przed** przechwytywaniem SPI (DMA 0–2), uruchamia `VirtualLcd::beginCore0`, ustawia obrót/skalę/ramkę, buduje ekran startowy, startuje HDMI, rejestruje funkcję bezczynności dla testów, wypisuje ustawienia, uruchamia konsolę |
| `loop()` | 0 | `VirtualLcd::loopCore0`, `HdmiOutput::poll`, `SerialConsole::poll`, `ButtonMenu::poll` |
| `setup1()` | 1 | czeka na rdzeń 0, potem `VirtualLcd::beginCore1` (start PIO + DMA) |
| `loop1()` | 1 | `VirtualLcd::loopCore1` – dekodowanie |

## `src/VirtualLcd.h / .cpp` – klasa `VirtualLcd`

Obiekt centralny. Implementuje `SpiSink` (odbiera zdekodowany strumień SPI), jest właścicielem
bieżącego sterownika (`LcdDriver`), `FrameBuffer`, `PioSpiCapture`, `Backlight` i obiektów testów.
`kDrivers[]` w pliku .cpp to **rejestr sterowników** (nazwa, fabryka, lista paneli).

| Element | Co robi |
|---|---|
| `beginCore0(config)` | rezerwuje bufor obrazu na największy sterownik, wybiera sterownik z konfiguracji (w razie błędu pierwszy z listy), startuje pomiar LED, ustawia piny testów |
| `loopCore0()` | pomiar LED, wykonuje zleconą próbę pętli / demo |
| `beginCore1()` / `loopCore1()` | start przechwytywania / dekodowanie + obsługa zleceń od rdzenia 0 (w RAM) |
| `selectDriver(nazwa, rozdz)` | zmiana sterownika/rozdzielczości; wykonuje ją rdzeń 1 między porcjami danych (zlecenie + czekanie), więc gorąca ścieżka nie potrzebuje blokady |
| `driverCount/driverName/panelCount/panel/findPanel` | statyczny dostęp do rejestru (konsola, kreator, ekran startowy) |
| `status()` | migawka: sterownik, panel, ekran wł./inwersja, podświetlenie, liczniki komend, statystyki przechwytywania |
| `takeDirty`, `copyView`, `copyRegion` | zmieniony obszar / kopiowanie pikseli (weryfikacja testu pętli) |
| `frameBuffer()`, `currentPanel()`, `frameBusy()`, `driverSeq()` | dla HDMI: bezpośredni dostęp do bufora, flaga „bufor zmienia rozmiar”, licznik zmian |
| `runTestPattern()` | zleca sterownikowi narysowanie obrazu testowego |
| `onReset/onCommand/onData` | `SpiSink` – przekazanie do sterownika (rdzeń 1, RAM) |

## `src/FrameBuffer.h / .cpp` – klasy `Rect`, `FrameBuffer`

Obraz pamięci sterownika w RGB565 w SRAM. `reserve()` przydziela pamięć raz (bez fragmentacji
sterty przy zmianie sterownika), `begin(w, h)` ustawia rozmiar i czyści, `setPixel/row/fill`
zapisują piksele, `markDirty/markAllDirty/takeDirty` śledzą zmieniony prostokąt pod sekcją
krytyczną wspólną dla obu rdzeni.

## `src/Backlight.h / .cpp` – klasa `Backlight`

Mierzy wypełnienie sygnału na pinie LED wyświetlacza licznikiem PWM w trybie „B high” (pin musi
być nieparzystym GPIO). `begin(pin)`, `poll()` co 50 ms, `measured()` = 0–100 %.
Widoczne w `status`; jeszcze nie wpływa na obraz HDMI.

## `src/Settings.h / .cpp` – `LcdSettings`, `HdmiSettings`, przestrzeń `Settings`

Struktury ustawień i ich zapis w LittleFS (`/lcd.bin`, `/hdmi.bin`, nagłówek „VLCD” + rozmiar
struktury – inna wersja struktury = wartości domyślne). `loadLcd/saveLcd/loadHdmi/saveHdmi`.
`LcdSettings`: sterownik, rozdzielczość, obrót, skala, pomijanie podświetlenia. `HdmiSettings`:
tryb 640/720, kolor ramki, powiększenie 1,33, korekta proporcji 16:9.

## `src/capture/`

| Plik | Zawartość |
|---|---|
| `SpiCapture.h` | interfejsy: `SpiSink` (onReset/onCommand/onData), `SpiPins`, `SpiCaptureStats` (bajty, komendy, overruns, rxStalls, smRestarts, obciążenie…), abstrakcyjna `SpiCapture` |
| `spi_capture.pio` | program PIO: czeka na CS = 0, potem 8× (SCK w górę → wsuwa MOSI + D/C, SCK w dół); autopush 16 bitów = jeden bajt SPI. 3 instrukcje na bit (zapas ok. 58 MHz SPI przy 240 MHz) |
| `spi_capture.pio.h` | generowany przez `tools/pioasm.py` – nie edytować |
| `PioSpiCapture.h/.cpp` | `PioSpiCapture`: `begin()` konfiguruje piny, maszynę stanów PIO i kanał DMA do pierścienia 32 KB; `poll()` (rdzeń 1, RAM) dekoduje wszystko, co zapisało DMA – tablica 64 KB słowo → bajt, bajty danych zbierane porcjami, komenda najpierw oddaje dane; pilnuje RST (zbocze opadające → `onReset`), restartuje PIO po urwanym bajcie, ponownie uzbraja DMA, wykrywa przepełnienia, mierzy obciążenie rdzenia 1 |

## `src/drivers/`

| Plik | Zawartość |
|---|---|
| `LcdDriver.h` | `PanelSize` (nazwa, rozmiar, przesunięcie okna, okrągły, cechy bgr/inverted) i abstrakcyjna `LcdDriver`: `nativeWidth/Height`, `attach(FrameBuffer*)`, `setPanel`, `reset`, `command`, `data`, `displayOn`, `inverted`, `testInit` |
| `MipiDcsDriver.h/.cpp` | `MipiDcsDriver` – wspólna logika MIPI DCS: SWRESET, SLPIN/OUT, INVON/OFF, DISPON/OFF, okno CASET/RASET, zapis pikseli RAMWR/RAMWRC z autoinkrementacją, MADCTL (MY/MX/MV/BGR + lustro panelu), COLMOD 16/18 bit (18 bit zamieniane na RGB565), `PanelTraits`; pomocnicze `onParam` (miejsce na komendy producenta), `setScanMirror`, `send`, `testFillRect`, `testPattern` |
| `Ili9341Driver.h` | ILI9341 240×320, BGR, lustro X; obsługa `0xB6` SS/GS – kierunek skanowania (LovyanGFX) |
| `Ili9488Driver.h` | ILI9488 320×480, kolor 18 bit po SPI (3 bajty/piksel), BGR, lustro X, `0xB6` jak ILI9341; bufor obrazu 300 KB |
| `St7796Driver.h` | ST7796/ST7796S 320×480, kolor 16 bit (COLMOD 0x55, TFT_eSPI) albo 18 bit, BGR, lustro X, `0xB6` jak ILI9341; komendy producenta (`0xF0`, `0xE8`, gamma) pomijane; ten sam bufor 300 KB co ILI9488 |
| `St7789Driver.h` | ST7789, pamięć 240×320, IPS (odwrócone kolory), panele 240×320 … 76×284 z przesunięciem okna |
| `Gc9a01Driver.h` | GC9A01 240×240 okrągły, BGR, lustro X, IPS, `0xB6` jak ILI9341 |
| `St7735Base.h` | wspólny ST7735: pamięć 132×162, lustro X+Y, panele 128×160, 128×128, 80×160 (BGR/IPS wg panelu) |
| `St7735Driver.h`, `St7735RDriver.h`, `St7735SDriver.h` | wersje układu – różni się tylko nazwa (sekwencje startowe różnią się w profilach testu) |

## `src/hdmi/HdmiOutput.h / .cpp` – klasa `HdmiOutput` (statyczna)

HDMI przez Adafruit DVI HSTX w trybie `DVHSTXScanline` – bez bufora ramki 640×480.

| Element | Co robi |
|---|---|
| `create(width)` | tworzy `DVHSTXScanline` (640 → 640×480, 720 → 720×480); zajmuje DMA 0–2 – wołać najpierw |
| `begin(lcd)` | startuje HSTX z funkcją linii na bieżącym rdzeniu (0) |
| `setRotation/setScale/setBorder/setZoom/setAspect` | ustawienia widoku, stosowane przez `poll()`; `setZoom` = powiększenie 1,33 (obraz ×4/3 w obu osiach, pomijane, gdy się nie mieści); `setAspect` = korekta 16:9 (obraz ×3/4 w poziomie). Niecałkowite współczynniki: najbliższy sąsiad z krokiem 16.16 (`xStep`/`yStep`) |
| `poll()` | rdzeń 0: po zmianie sterownika/panelu/ustawień/wł. ekranu/inwersji przelicza `Geometry` (wskaźnik początku, kroki X/Y dla obrotu, skala, przesunięcia) w nieaktywnej kopii i podmienia wskaźnik; kończy ekran startowy przy pierwszych bajtach SPI |
| `splashTextInverse/splashFill/setMenu` | menu na przyciskach w tej samej bitmapie: podświetlony wiersz, pasek przewijania, pokazanie menu (dane SPI go nie zdejmują) |
| `splashClear/splashText/setWaiting/waiting` | ekran startowy „CZEKAM NA SYGNAL”: bitmapa 1-bit 320×140 pokazywana 2×, tekst fontem 5×7 |
| `width/height/frameCount/activeScale/activeZoom/takeMaxLineUs` | informacje dla `status` |
| `drawLine` (wewnętrzna, RAM, przerwanie) | składa jedną linię wyjścia: ramka, piksele czytane wzdłuż obróconego wiersza ze skalą całkowitą (zapis 32-bit), XOR dla inwersji; przy skali ≥ 2 powtarza zapamiętaną linię; mierzy czas SysTickiem |

## `src/console/SerialConsole.h / .cpp` – klasa `SerialConsole`

Konsola USB: echo, Backspace, znak zachęty `> `. `poll()` czyta znaki, `execute()` wykonuje komendy
(`status`, `drivers`, `driver`, `rot`, `scale`, `border`, `zoom`, `aspect`, `backlight`, `mode`, `save`, `pattern`,
`test`, `demo`, `reboot`, `show`, `config`). **Kreator `config`** wypisuje
pytania i czyta odpowiedzi; same pytania są w `ConfigWizard`.
`printConfig()` wypisuje ustawienia (start, `show`), `buildSplash()` wypełnia ekran startowy HDMI
(pod tytułem wersja z `Version.h`; linia z pinami pokazuje numery GPIO z `Config.h`).

## `src/ConfigWizard.h / .cpp` – klasa `ConfigWizard`

Pytania o ustawienia bez tekstów, wspólne dla konsoli i menu na przyciskach: kroki (sterownik → rozdzielczość →
obrót → skala → podświetlenie → tryb → powiększenie → korekta → ramka → koniec) na kopii ustawień.
`start()`, `optionCount()`, `currentOption()`, `choose()`, `keep()`, `chooseBorder()`, `back()`, `stop()`;
`apply()` stosuje ustawienia i opcjonalnie je zapisuje.

## `src/menu/ButtonMenu.h / .cpp` – klasa `ButtonMenu`

Menu ustawień na HDMI z przyciskami GÓRA, DÓŁ, OK; kompilowane tylko przy `VLCD_BUTTONS 1`. `poll()` (rdzeń 0)
eliminuje drgania styków (20 ms), rozpoznaje przytrzymanie OK przez 1 s i powtarza GÓRA/DÓŁ; `draw()` rysuje pytanie,
listę (podwójny rozmiar, gdy się mieści, przewijaną powyżej 8 pozycji) i podsumowanie; `apply()` pokazuje wynik.
Zamyka się po minucie bez przycisków i po starcie kreatora w konsoli; otwarcie menu przerywa kreator w konsoli.

## `src/test/`

| Plik | Zawartość |
|---|---|
| `SpiLcdMaster.h/.cpp` | `LoopbackPins`, `LcdInitCmd`, `LcdProfile` (sekwencje startowe skopiowane z bibliotek Adafruit / TFT_eSPI dla ILI9488 i ST7796 + MADCTL dla rotacji 0/1, `kProfiles[]`, `bytesPerPixel` 2/3), `SpiLcdMaster` – sprzętowe SPI master udające bibliotekę LCD: `open/close`, `hardwareReset`, `init`, `command`, `data`, `window`, `fillRect`, `pushPixels`, `pushImage`; `setIdleHook/idle/waitMs` utrzymują konsolę w czasie testów |
| `LoopbackTester.h/.cpp` | `LoopbackTester`: `checkWires()` przełącza każdy przewód i sprawdza wejście; `start("STER[/ROZDZ][@MHz]"\|"all")`, `runPending()` wysyła znany obraz przy 10/20/40 MHz, potem `verify()` porównuje bufor piksel po pikselu, sprawdza obrót (MADCTL), liczbę bajtów, stan ekranu |
| `DemoSender.h/.cpp` | `DemoSender`: animowane demo przez przewody autotestu – losowe prostokąty, kolorowe napisy, zegar ze sprite przez 5 s (jak sprite w TFT_eSPI) |
| `TestLog.h/.cpp` | `TestLog`: jeden test naraz (`begin/end`), `log()` wypisuje `[test] …` w konsoli i zapamiętuje tekst |
| `Font5x7.h` | font 5×7 (spacja, cyfry, A–Z, `: - . ! /`) – demo i ekran startowy HDMI |

## `src/lang/` – wersje językowe

Każdy tekst wypisywany w konsoli albo rysowany na ekranie to makro `TXT_…`, dzięki czemu nadal
działa sprawdzanie formatu `printf` i sklejanie literałów. Język wybiera się przy kompilacji
przez `VLCD_LANGUAGE` w `include/Config.h` (`VLCD_LANG_PL`, `_EN`, `_DE`, `_FR`, `_ES`, `_CS`, `_RU`).

| Plik | Zawartość |
|---|---|
| `Lang.h` | jedyny nagłówek dołączany przez kod; numeruje języki (`VLCD_LANG_XX`) i wybiera `lang_xx.h` wg `VLCD_LANGUAGE` (jedna linia `#elif` na język); `#error` dla nieznanego języka |
| `lang_pl.h` | teksty po polsku |
| `lang_en.h` | teksty po angielsku |
| `lang_de.h`, `lang_fr.h`, `lang_es.h`, `lang_cs.h` | teksty po niemiecku, francusku, hiszpańsku, czesku (ASCII, bez znaków diakrytycznych) |
| `lang_ru.h` | teksty po rosyjsku: konsola cyrylicą (UTF-8), napisy ekranowe w transliteracji |

Grupy nazw: `TXT_MAIN_*`, `TXT_VLCD_*`, `TXT_CAPTURE_*` … (komunikaty startu i modułów),
`TXT_HELP`, `TXT_CFG_*` (`show`), `TXT_WIZ_*` (kreator `config`), `TXT_CMD_*` (odpowiedzi komend),
`TXT_STATUS_*`, `TXT_TEST_*` / `TXT_DEMO_*` (log `[test]`), `TXT_SPLASH_*` (ekran startowy HDMI), `TXT_MENU_*` (menu na przyciskach),
`TXT_LCD_*` (napisy demo rysowane na LCD). Napisy ekranowe tylko znakami fontu 5×7, teksty konsoli
w ASCII (rosyjski: cyrylica w UTF-8; `TestLog` i linia sprawdzania przewodów mają na to większe bufory). Nowy język: skopiować `lang_en.h` do `lang_xx.h`, przetłumaczyć, dopisać numer
i jedną linię `#elif` w `Lang.h`, ustawić `VLCD_LANGUAGE` na `VLCD_LANG_XX`.

## Pozostałe pliki

| Plik | Zawartość |
|---|---|
| `platformio.ini` | płytka, rdzeń arduino-pico, `f_cpu = 150 MHz` (wymóg biblioteki), LittleFS 64 KB, zależność biblioteki, skrypt pioasm |
| `tools/pioasm.py` | skrypt przed kompilacją: generuje `*.pio.h` z `*.pio`, gdy się zmienił |
