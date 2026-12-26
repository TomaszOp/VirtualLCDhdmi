# Lista zmian

[English](CHANGELOG.md) · **Polski** · powrót do [README](README.pl.md)

Numery wersji według [SemVer](https://semver.org/lang/pl/): `GŁÓWNA.FUNKCJE.POPRAWKI`. Bieżący numer jest
w pliku [`include/Version.h`](include/Version.h).

## 1.0.1 – 2026-12-26

- Adres repozytorium na dole ekranu startowego, taki sam w każdym języku (`VLCD_REPO_URL` w `include/Version.h`).
- Ekran startowy i menu na przyciskach przesunięte o 20 pikseli w górę, żeby zmieścić adres.

## 1.0.0 – 2026-12-26

Pierwsza wersja z numerem.

- Emulowane sterowniki LCD SPI: ILI9341, ILI9488, ST7796, ST7789, GC9A01, ST7735 / ST7735R / ST7735S.
- Wyjście HDMI 640×480 albo 720×480, 60 Hz: skala 1–4× lub dopasowanie, powiększenie 1,33×, obrót, korekta
  proporcji 16:9, kolor ramki.
- Ekran startowy z numerem wersji, ustawieniami i numerami GPIO z `include/Config.h`.
- Konsola USB (numer wersji w powitaniu i w `status`) z kreatorem `config` krok po kroku; ustawienia zapisywane we flashu.
- Opcjonalne menu ustawień na ekranie, obsługiwane trzema przyciskami.
- Teksty konsoli i ekranu w 7 językach: polski, angielski, niemiecki, francuski, hiszpański, czeski, rosyjski.
- Język, przyciski i piny w jednym pliku `include/Config.h`; zły pin zatrzymuje kompilację z komunikatem.
- Test pętli zwrotnej i demo.
