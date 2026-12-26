# VirtualLcd HDMI – dodawanie kolejnych sterowników LCD

[English](NEW_LCD.MD) · **Polski** · powrót do [README](../README.pl.md)

Większość sterowników LCD na SPI (ILI9xxx, ST77xx, GC9xxx, HX8357…) mówi **MIPI DCS**: CASET/RASET
ustawiają okno, RAMWR zapisuje piksele, MADCTL obrót/lustro/BGR, COLMOD głębię koloru (16 lub
18 bit), INVON/INVOFF, SLPOUT/DISPON. Wszystko to obsługuje już `MipiDcsDriver`, więc nowy
sterownik to zwykle jeden mały plik nagłówkowy.

1. **Utwórz `src/drivers/XxxDriver.h`** – skopiuj najbliższy istniejący (np. `St7789Driver.h`):
   - `kName` – nazwa w konsoli, kreatorze, zapisanych ustawieniach i profilach testu
     (maks. 15 znaków);
   - `kPanels[]` – rozmiary paneli z tym sterownikiem: `{"nazwa", szer, wys, x, y}`, gdzie `x, y`
     to przesunięcie widocznego okna w pamięci sterownika (w bibliotekach colstart/rowstart).
     Pierwszy wpis = domyślny. Pola opcjonalne: `round` (okrągła maska), `bgr`, `inverted`
     (cechy konkretnej szyby, jak w ST7735);
   - konstruktor przekazuje `PanelTraits` do `MipiDcsDriver`: rozmiar pamięci w orientacji natywnej
     (`width`, `height`), `bgr` (panel BGR), `mirrorX`/`mirrorY` (panel zamontowany w lustrze –
     porównaj z MADCTL, który Adafruit/TFT_eSPI wysyłają dla rotacji 0), `inverted` (panel IPS,
     który potrzebuje INVON do normalnych kolorów);
   - `testInit()` – minimalna sekwencja startowa + `testPattern(panel)` (komenda `pattern`).
2. **Komendy producenta** – nieznane komendy i ich parametry są pomijane, co wystarcza dla gammy
   i zasilania. Jeśli komenda zmienia obraz (np. ILI9341 `0xB6` – kierunek skanowania), nadpisz
   `onParam(cmd, index, value)` i wywołaj `setScanMirror()` albo własną logikę (patrz `Ili9341Driver.h`).
3. **Zarejestruj sterownik** w `src/VirtualLcd.cpp` – `#include` nagłówka i linia w `kDrivers[]`.
   To wszystko dla konsoli: `drivers`, `driver`, kreator `config` i ekran startowy czytają tę listę.
4. **Profil testu pętli** w `src/test/SpiLcdMaster.cpp` – sekwencja startowa skopiowana z popularnej
   biblioteki (tablica `LcdInitCmd`: komenda, liczba parametrów, parametry, opóźnienie ms) i wpis
   w `kProfiles[]` z rozmiarem pamięci i wartościami MADCTL, których biblioteka używa dla rotacji 0 i 1.
   Bez profilu sterownik działa, tylko `test`/`demo` nie mogą do niego nadawać.
5. **Pamięć** – bufor obrazu jest przydzielany raz, na największy sterownik z `kDrivers`
   (`szer × wys × 2` bajty). 320×480 (ILI9488) = 300 KB mieści się w 520 KB SRAM
   (zostaje ok. 70 KB sterty); większe panele się nie zmieszczą.
6. **Kolor 18 bit** (COLMOD 0x66, 3 bajty na piksel – np. ILI9488 po SPI) `MipiDcsDriver` już
   zamienia na RGB565 (także w szybkiej ścieżce); w profilu testu ustaw `bytesPerPixel = 3`.
7. **Test**: kompilacja, potem `drivers` (czy jest na liście?), `driver XXX`, `pattern` (obraz na TV),
   `test XXX` i `test XXX@40` na [przewodach autotestu](../README.pl.md#podłączenie-płytka-wzorcowa) (0 błędnych pikseli, rotacja OK, liczba bajtów
   OK), na końcu prawdziwy mikrokontroler z biblioteką. Obserwuj `status`: `overruns` musi zostać 0.
