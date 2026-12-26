# Virtual Lcd RP2350 HDMI

[English](README.md) · **Polski**

Pokaż obraz z dowolnego wyświetlacza LCD SPI na monitorze lub telewizorze HDMI

![Dowolny mikrokontroler → RP2350 → HDMI → TV](doc/img/diagram.svg)

<table>
  <tr>
    <td width="50%"><a href="doc/img/connecting_web.jpg"><img src="doc/img/connecting_web.jpg" alt="ESP32 podłączony do płytki RP2350, adapter HSTX DVI i kabel HDMI"></a></td>
    <td width="50%"><a href="doc/img/tv_web.jpg"><img src="doc/img/tv_web.jpg" alt="yoRadio działające na ESP32, pokazane na telewizorze"></a></td>
  </tr>
  <tr>
    <td><sub>ESP32 → RP2350 (Feather) → adapter HSTX DVI → HDMI</sub></td>
    <td><sub><b>yoRadio</b> (radio internetowe na ESP32, oprogramowanie bez zmian) na telewizorze<br></sub></td>
  </tr>
</table>

**Film:** [VirtualLcd HDMI na YouTube](https://youtu.be/FLE7_xIxr7U)

## Szybki start

1. **Podłącz** piny LCD mikrokontrolera do płytki RP2350 (Adafruit Feather RP2350 HSTX), a płytkę do telewizora przez HDMI:
   MOSI → A0, D/C → A1, SCK → A2, CS → A3, RST → D24, GND → GND. Sygnały muszą mieć 3,3 V.
   Szczegóły: [Podłączenie](#podłączenie-płytka-wzorcowa).
2. **Wgraj** program do RP2350: otwórz projekt w PlatformIO i uruchom `pio run -t upload`. Na telewizorze pojawi się
   „WAITING FOR SIGNAL” (w polskiej wersji językowej „CZEKAM NA SYGNAL”).
   Szczegóły: [Kompilacja i wgrywanie](#kompilacja-i-wgrywanie).
3. **Wybierz sterownik** i rozdzielczość, takie same jak w Twoim programie: wpisz `config` w konsoli
   (`pio device monitor`) i zapisz albo przytrzymaj przycisk OK przez 1 sekundę, jeśli podłączyłeś przyciski.
   Szczegóły: [Konfiguracja](#konfiguracja).
4. **Zrestartuj mikrokontroler** – obraz z jego LCD pojawi się na telewizorze.

Coś nie działa? Zobacz [Rozwiązywanie problemów](#rozwiązywanie-problemów).

## Co robi urządzenie

VirtualLcd HDMI zamienia płytkę z **RP2350** w *wirtualny wyświetlacz SPI*.
Podłączasz go do pinów LCD dowolnego mikrokontrolera (ESP32, STM32, RP2040…), a obraz, który
program rysuje na swoim „LCD”, pojawia się na monitorze lub telewizorze przez HDMI.

- Program na drugim mikrokontrolerze i jego biblioteka graficzna (Adafruit GFX, TFT_eSPI,
  LovyanGFX…) pozostają **bez zmian** – RP2350 zachowuje się jak prawdziwy sterownik wyświetlacza.
- Emulowane sterowniki: **ILI9341** (240×320), **ILI9488** (320×480, kolor 18 bit), **ST7796** (320×480), **ST7789** (240×320, 240×280, 240×240, 172×320,
  170×320, 135×240, 76×284), **GC9A01** (240×240 okrągły), **ST7735 / ST7735R / ST7735S**
  (128×160, 128×128, 80×160).
- **SPI mode 0**, do 40 MHz; częstotliwości zegara nie trzeba ustawiać, emulator podąża za sygnałem SCK.
  SPI jest dekodowane przez PIO + DMA na rdzeniu 1; HDMI generuje blok HSTX RP2350 na
  rdzeniu 0, bez bufora ramki 640×480 (każda linia składana na bieżąco).
- HDMI 640×480@60 lub 720×480@60, skala całkowita 1–4× lub „dopasuj”, obrót 0/90/180/270,
  obraz wyśrodkowany z ramką w wybranym kolorze.
- Po starcie TV pokazuje zapisane ustawienia i napis **„CZEKAM NA SYGNAL”** aż do pierwszych
  danych SPI.
- Konfiguracja przez konsolę USB (kreator `config`) albo opcjonalne menu na ekranie z trzema przyciskami,
  zapis we flashu.
- Wbudowany autotest: RP2350 może sam nadawać na swoje wejście przez kilka przewodów
  (test pętli, demo).

Przykład (zdjęcia na górze): **[yoRadio](https://github.com/e2002/yoradio)** – radio internetowe
na ESP32 ze zwykłą konfiguracją wyświetlacza SPI – pokazane na telewizorze bez żadnej zmiany
oprogramowania; tylko przewody LCD idą do RP2350 zamiast do wyświetlacza.

Zastosowania: podgląd małego wyświetlacza na dużym ekranie w czasie pisania programu, pokazy
i nauka, nagrywanie interfejsu urządzenia, testy GUI bez fizycznego LCD.

## Sprzęt

- dowolna płytka z RP2350, która wyprowadza GPIO12–19 na złącze DVI/HDMI (patrz niżej); płytka
  wzorcowa: Adafruit Feather RP2350 with HSTX + adapter Adafruit 22-pin FPC HSTX → DVI
- Kabel HDMI, monitor/TV obsługujący 640×480 lub 720×480
- Przewody do pinów LCD mikrokontrolera **i wspólna masa (GND)**

> Piny RP2350 to **tylko 3,3 V**. Mikrokontrolery 5 V (np. Arduino na AVR) wymagają konwertera poziomów.

- **HSTX jest w każdym układzie RP2350** (RP2350A i RP2350B): blok High-Speed Serial Transmit
  jest zawsze na **GPIO12–19**. Generuje sygnał DVI/HDMI (3 pary danych TMDS + para zegara) bez
  udziału procesora – płytka musi tylko doprowadzić te 8 pinów do złącza HDMI/DVI.
- Reszta korzysta z tego, co ma każdy RP2350: **PIO + DMA** do przechwytywania SPI, dwa rdzenie
  Cortex-M33, **520 KB SRAM** na bufor obrazu (300 KB, zawsze rezerwowane na największy sterownik, 320×480), flash na ustawienia i USB na
  konsolę. **PSRAM nie jest potrzebny** (8 MB PSRAM Feathera nie jest używane).
- Adafruit Feather RP2350 with HSTX to tylko **przetestowana płytka wzorcowa** – ma piny HSTX na
  złączu FPC, więc gotowy adapter DVI po prostu się wpina. Inne możliwości: Raspberry Pi Pico 2 /
  Pico 2 W z nakładką DVI/HDMI (np. Pimoroni Pico DV, „DVI Sock”), płytki Pimoroni z HDMI albo
  własna płytka.

Co zmienić dla innej płytki:

1. `platformio.ini` – `board =` swojej płytki (np. `rpipico2`, `rpipico2w`); zostaw
   `board_build.f_cpu = 150000000L`.
2. `include/Config.h` – `kPinMosi` … `kPinCs`: cztery **kolejne** wolne GPIO na MOSI, D/C, SCK, CS (nie 12–19);
   `kPinRst` dowolny GPIO; `kPinBacklight` **nieparzysty** GPIO; `kTest…` na pinach sprzętowego SPI; `kButton…` dowolne wolne GPIO.
   Np. Pico 2: MOSI GP2, D/C GP3, SCK GP4, CS GP5, RST GP6, LED GP7,
   przyciski GP20, GP21, GP22 (GP23 i GP29 nie są tam wyprowadzone).
3. `src/hdmi/HdmiOutput.cpp` – `DVHSTX_PINOUT_DEFAULT` pochodzi z wariantu płytki, który definiuje piny
   HSTX (jak Feather). W innym przypadku podaj kolejność swojego złącza:
   `DVHSTXPinout{clk, d0, d1, d2}` (dodatni GPIO każdej pary, np. `{14, 18, 16, 12}` na Featherze).

## Podłączenie (płytka wzorcowa)

| Sygnał LCD | Pin Feathera | GPIO |
|---|---|---|
| MOSI (SDA/DIN) | A0 | 26 |
| D/C (RS/A0) | A1 | 27 |
| SCK (SCL/CLK) | A2 | 28 |
| CS | A3 | 29 |
| RST | D24 | 24 |
| LED / podświetlenie (opcjonalnie) | D25 | 25 |
| GND | GND | – |

MOSI, D/C, SCK i CS muszą być kolejnymi GPIO (PIO czyta je razem). MISO nie jest używane.

Przykład – ESP32-S3 z TFT_eSPI (`TFT_MOSI 11, TFT_SCLK 12, TFT_CS 46, TFT_DC 10, TFT_RST 9`):
GPIO11 → A0, GPIO10 → A1, GPIO12 → A2, GPIO46 → A3, GPIO9 → D24, GND → GND.

**Przewody do autotestu** (drugi mikrokontroler odłączony):
D10 → A2, D11 → A0, D9 → A1, D6 → A3, D5 → D24.

### Piny wyjścia HDMI

Obecne GPIO sygnału HDMI (Feather, na złączu HSTX płytki; wpina się w nie adapter DVI, bez dodatkowych przewodów):

| Sygnał HDMI | GPIO (+) | GPIO (−) |
|---|---|---|
| Zegar (CLK) | 14 | 15 |
| Dane 0 (D0) | 18 | 19 |
| Dane 1 (D1) | 16 | 17 |
| Dane 2 (D2) | 12 | 13 |

Kolejność pochodzi z definicji płytki (`DVHSTX_PINOUT_DEFAULT` w `src/hdmi/HdmiOutput.cpp`). Na innej płytce może być
inna, ale zawsze w zakresie GPIO12–19; jak ją zmienić: [Sprzęt](#sprzęt), punkt 3.

## Kompilacja i wgrywanie

Potrzebny [PlatformIO](https://platformio.org/) (rozszerzenie VS Code albo CLI).

```bash
pio run                 # kompilacja
pio run -t upload       # wgranie (picotool)
pio device monitor      # konsola, 115200
```

Za pierwszym razem (albo gdy wgrywanie się nie udaje): przytrzymaj **BOOT**, naciśnij **RESET**,
puść BOOT – płytka pojawi się jako dysk `RP2350`; potem ponownie `pio run -t upload` (albo skopiuj
`.pio/build/feather_rp2350_hdmi/firmware.uf2` na ten dysk).

`platformio.ini` używa platformy maxgerhardt z rdzeniem arduino-pico i
`board_build.f_cpu = 150000000L` – tego wymaga biblioteka Adafruit DVI HSTX, która sama
przestawia zegar na 240 MHz.

**Ustawienia kompilacji** są w jednym pliku, [`include/Config.h`](include/Config.h): język, menu na przyciskach
(włącznik i piny), piny wejściowe emulatora, pin LED i piny autotestu. W `platformio.ini` są tylko ustawienia
płytki i kompilatora. Zły pin (zajęty, powtórzony, nie po kolei) zatrzymuje kompilację z komunikatem.

**Wersja językowa.** Komunikaty konsoli i napisy na ekranie (ekran startowy, demo) są dostępne
po polsku, angielsku, niemiecku, francusku, hiszpańsku, czesku i rosyjsku. Język wybiera się
w `include/Config.h`, potem trzeba skompilować ponownie:

```cpp
#define VLCD_LANGUAGE VLCD_LANG_PL   // VLCD_LANG_PL, _EN, _DE, _FR, _ES, _CS albo _RU
```

Wszystkie teksty są w `src/lang/` – jeden plik na język (`lang_pl.h`, `lang_en.h`, `lang_de.h`,
`lang_fr.h`, `lang_es.h`, `lang_cs.h`, `lang_ru.h`).
Nowy język: skopiuj `lang_en.h` do `lang_xx.h`, przetłumacz teksty (zostaw wszystkie nazwy `TXT_`
i znaczniki `%` w tej samej kolejności), dopisz numer `VLCD_LANG_XX` i jedną linię `#elif`
w `src/lang/Lang.h`, a potem ustaw `VLCD_LANGUAGE` na `VLCD_LANG_XX`. Napisy ekranowe mogą używać tylko A–Z, 0–9, spacji i `: - . ! /` (font 5×7),
dlatego litery narodowe są pisane bez znaków diakrytycznych, a rosyjskie napisy ekranowe
w transliteracji (np. `ZHDU SIGNAL`). Teksty konsoli są w ASCII bez znaków diakrytycznych,
oprócz rosyjskiego, który używa cyrylicy w UTF-8 (`pio device monitor` pokazuje ją poprawnie).

## Konfiguracja

Otwórz konsolę (`pio device monitor`) i wpisz **`config`**. Kreator pyta po kolei o:

1. sterownik LCD
2. rozdzielczość (rozmiar panelu)
3. obrót na HDMI (0 / 90 / 180 / 270)
4. skalę (dopasuj, 1×–4×; za duża zostaje zmniejszona do mieszczącej się)
5. podświetlenie (pomijaj = zawsze 100 % albo mierz pin LED)
6. tryb HDMI (640×480 / 720×480 – działa po restarcie)
7. powiększenie ×1,33 (domyślnie wyłączone) – powiększa obraz 4/3 w **obu** osiach, np. ILI9488 po `rot 90`:
   480×320 → 640×426 (cała szerokość); pomijane automatycznie, gdy powiększony obraz by się nie zmieścił
8. korekta proporcji 16:9 (domyślnie wyłączona) – osobna opcja dla monitorów rozciągających 4:3 do 16:9 (koła
   wychodzą jako elipsy): obraz jest ściskany w poziomie do 3/4, więc po rozciągnięciu przez monitor wygląda
   poprawnie. Jeśli telewizor ma tryb obrazu 4:3, najprościej użyć jego
9. kolor ramki (z listy albo `RRGGBB`)

Każdy krok to lista numerowana, `<- teraz` oznacza obecne ustawienie (`<- current` w wersji angielskiej); **Enter** zostawia je bez
zmian, **`q`** przerywa. Na końcu: 1) zapisz i zastosuj, 2) zastosuj bez zapisu, 3) anuluj.

### Menu na przyciskach

Na te same pytania można odpowiedzieć na telewizorze trzema przyciskami, bez komputera. Włącznik menu i piny są
w `include/Config.h`:

```cpp
#define VLCD_BUTTONS 1            // 1 = włączone, 0 = wyłączone
constexpr int kButtonUp = 20;     // GÓRA, Feather: pin MI
constexpr int kButtonDown = 22;   // DÓŁ, Feather: pin SCK
constexpr int kButtonOk = 23;     // OK, Feather: pin MO
```

Każdy przycisk zwiera swój pin do **GND**; rezystory nie są potrzebne.

| Przycisk | Menu zamknięte | Menu otwarte |
|---|---|---|
| GÓRA / DÓŁ | – | przesuwa podświetlenie (lista się zapętla, przytrzymanie powtarza) |
| OK | – | wybiera i przechodzi do następnego pytania |
| OK przytrzymany 1 s | otwiera menu | poprzednie pytanie; przy pierwszym zamyka menu |

Podświetlenie startuje na obecnej wartości (`TERAZ`), więc samo klikanie OK niczego nie zmienia. Po ostatnim pytaniu
jest podsumowanie i wybór: zapisz i zastosuj, tylko zastosuj (do restartu), anuluj. Menu zostaje na ekranie, gdy
mikrokontroler wysyła obraz; obraz jest w tym czasie dalej odbierany. Po minucie bez przycisków menu zamyka się bez
zmian. Kolor ramki wybiera się z listy; dowolny kolor `RRGGBB` można ustawić w konsoli i wtedy jest w menu jako
`WLASNY`. Nowy tryb HDMI wymaga zapisu i restartu. Przy `VLCD_BUTTONS 0` menu nie jest kompilowane, a piny
zostają wolne.

Zapisane ustawienia są wczytywane po włączeniu i wypisywane w konsoli; `show` pokazuje je w każdej chwili.

Wskazówka: pionowy panel 240×320 mieści się na 640×480 tylko w skali 1×; `rot 90` daje skalę 2× (cały ekran).
ILI9488 / ST7796 320×480 jest pokazywany w skali 1× (w pionie wypełnia wysokość; `rot 90` daje 480×320, `rot 90` + `zoom on` daje 640×426).

## Komendy konsoli

| Komenda | Opis |
|---|---|
| `config` | konfiguracja krok po kroku z zapisem |
| `show` | aktualne ustawienia |
| `status` | wersja programu i stan emulatora: bajty/komendy SPI, przepełnienia, obciążenie rdzenia 1, klatki HDMI, najdłuższa linia, zegar, wolna pamięć |
| `drivers` | lista sterowników i rozdzielczości |
| `driver NAZWA [ROZDZ]` | np. `driver ST7789 135x240` |
| `rot 0\|90\|180\|270` | obrót |
| `scale 0..4` | 0 = dopasuj |
| `border RRGGBB` | kolor ramki |
| `zoom on\|off` | powiększenie ×1,33 w obu osiach (np. 480×320 → 640×426) |
| `aspect on\|off` | korekta proporcji 16:9: obraz ściśnięty w poziomie do 3/4 |
| `backlight on\|off` | on = wg pinu LED, off = zawsze 100 % |
| `mode 640\|720` | tryb HDMI (po `save` i `reboot`) |
| `save` | zapis ustawień do flasha |
| `pattern` | obraz testowy aktualnego sterownika |
| `test [STER[/ROZDZ][@MHz]\|all]` | test pętli (przewody autotestu), np. `test ST7789/135x240@40`, `test all` |
| `demo [STER [ROZDZ [MHz]]]` | animowane demo przez przewody autotestu |
| `reboot` | restart płytki |
| `help` | lista komend |

## Rozwiązywanie problemów

Zacznij od konsoli: `status` pokazuje, czy dochodzą dane SPI, a `show` wypisuje ustawienia.

**Brak obrazu HDMI (nie ma nawet ekranu startowego)**
- Sprawdź kabel HDMI i adapter oraz czy monitor przyjmuje 640×480@60 albo 720×480@60.
- Wypróbuj drugi tryb: `mode 720` (albo `mode 640`), `save`, `reboot`.
- `status`: jeśli licznik klatek HDMI rośnie, płytka generuje sygnał – szukaj przyczyny w adapterze, kablu albo
  monitorze. Na płytce innej niż Feather sprawdź też kolejność pinów HSTX (patrz [Piny wyjścia HDMI](#piny-wyjścia-hdmi)).

**Ekran stoi na „CZEKAM NA SYGNAL” („WAITING FOR SIGNAL”)**
- Nie doszedł żaden bajt SPI. Sprawdź SCK, CS i wspólną masę oraz czy program na mikrokontrolerze działa.
- CS musi być podłączony: bez niego wejście jest nieaktywne. Jeśli program nie steruje pinem CS, połącz wejście CS
  emulatora z GND.

**Dane SPI dochodzą, ale widać tylko kolor ramki**
- `on=0` w `status` oznacza, że sterownik nie dostał komend wybudzenia i włączenia ekranu. Biblioteka wysyła je tylko
  przy starcie, więc **zrestartuj mikrokontroler** po restarcie RP2350 oraz po zmianie sterownika lub rozdzielczości.
- Jeśli liczba komend SPI jest równa liczbie bajtów, prawdopodobnie nie jest podłączony D/C.

**Złe kolory, obraz przesunięty, ucięty albo w lustrze**
- Ustaw ten sam sterownik i rozdzielczość co w programie na mikrokontrolerze (`config` albo `driver NAZWA ROZDZ`),
  potem zrestartuj mikrokontroler.
- Czerwony zamieniony z niebieskim albo negatyw: wariant panelu w bibliotece (kolejność BGR/RGB, inwersja) różni się od emulowanego.
  Sprawdź ustawienia biblioteki albo wybierz inny sterownik lub rozdzielczość.
- Cały obraz obrócony: użyj `rot`.

**Zakłócenia, przypadkowe piksele, rozsypany obraz**
- Używaj **SPI mode 0**; inne tryby nie są obsługiwane. Niektóre biblioteki używają mode 3 dla modułów ST7789 bez pinu CS.
- Skróć przewody, poprowadź przewód GND obok SCK, zmniejsz zegar SPI w programie.
- Rosnące `smRestarts` w `status` to bajty urwane w połowie: zwykle zakłócenia na SCK lub CS.

**W `status` rosną `overruns` albo `rxStalls`**
- RP2350 nie nadąża i część danych przepada. Zmniejsz zegar SPI (obsługiwane jest do 40 MHz). Oba liczniki powinny zostać na 0.

**Powiększenie ×1,33 nie działa albo samo się wyłącza**
- Jest pomijane, gdy powiększony obraz się nie mieści; spróbuj `rot 90`. Wyłącza się też, z komunikatem w konsoli, gdy rysowanie
  linii trwa za długo.

**Przyciski nie reagują**
- Menu otwiera się po przytrzymaniu **OK przez 1 sekundę**; GÓRA i DÓŁ działają tylko w otwartym menu.
- Sprawdź `VLCD_BUTTONS 1` i piny w `include/Config.h` oraz czy każdy przycisk zwiera swój pin do GND. Menu zamyka się,
  gdy w konsoli działa kreator `config`.

**Wgrywanie się nie udaje**
- Wejdź w bootloader ręcznie: przytrzymaj **BOOT**, naciśnij **RESET**, puść BOOT (patrz [Kompilacja i wgrywanie](#kompilacja-i-wgrywanie)).

**Emulator czy przewody?** Odłącz mikrokontroler, podłącz [przewody autotestu](#podłączenie-płytka-wzorcowa)
i wpisz `test all`. Test najpierw sprawdza każdy przewód, a potem porównuje odebrany obraz piksel po pikselu.
Jeśli przejdzie, szukaj problemu w podłączeniu albo programie mikrokontrolera.

## Dodawanie kolejnych sterowników LCD

Nowy sterownik to zwykle jeden mały plik nagłówkowy. Instrukcja krok po kroku: **[doc/NEW_LCD.PL.MD](doc/NEW_LCD.PL.MD)**.

## Opis kodu

```
include/Config.h           ustawienia kompilacji: język, przyciski, piny
include/Version.h          numer wersji programu
src/
  main.cpp                 kolejność startu (HDMI przed przechwytywaniem SPI), podział rdzeni
  ConfigWizard.*           pytania o ustawienia wspólne dla konsoli i menu na przyciskach
  PinCheck.h               sprawdzanie pinów z Config.h przy kompilacji
  VirtualLcd.*             spina całość: rejestr sterowników, bufor obrazu, zlecenia dla rdzenia 1
  FrameBuffer.*            obraz pamięci sterownika w RGB565
  capture/                 przechwytywanie SPI: program PIO (spi_capture.pio) + pierścień DMA + dekoder (rdzeń 1, RAM)
  drivers/                 sterowniki MIPI DCS: baza MipiDcsDriver, ILI9341, ILI9488, ST7796, ST7789, GC9A01, ST7735*
  hdmi/HdmiOutput.*        Adafruit DVI HSTX w trybie linii; skalowanie/obrót w każdej linii; ekran startowy
  console/SerialConsole.*  konsola USB, kreator config
  menu/ButtonMenu.*        menu ustawień na HDMI obsługiwane przyciskami
  Settings.*               ustawienia w LittleFS (/lcd.bin, /hdmi.bin)
  Backlight.*              pomiar wypełnienia pinu LED (licznik PWM)
  test/                    test pętli, demo, nadajnik SPI udający biblioteki LCD
  lang/                    teksty w każdym języku (Lang.h wybiera lang_xx.h)
tools/pioasm.py            generuje *.pio.h przed kompilacją
```

Najważniejsze: obiekt HDMI powstaje przed przechwytywaniem SPI (biblioteka zajmuje kanały DMA 0–2);
przerwanie linii HDMI działa na rdzeniu 0, dekoder SPI sam na rdzeniu 1; gorące ścieżki w RAM.

Dokładny opis każdego pliku źródłowego, klas i funkcji: **[doc/SOURCE.PL.MD](doc/SOURCE.PL.MD)**.

Jeszcze nie ma: jasności podświetlenia na obrazie HDMI, okrągłej maski dla GC9A01.

## Wersja

Numer wersji (`GŁÓWNA.FUNKCJE.POPRAWKI`) jest w pliku [`include/Version.h`](include/Version.h). Widać go na ekranie
startowym, w powitaniu konsoli i w `status` – podaj go przy zgłaszaniu problemu.
Lista zmian: **[CHANGELOG.PL.md](CHANGELOG.PL.md)**.

## Licencja

GPL-3.0 – patrz [LICENSE](LICENSE).
