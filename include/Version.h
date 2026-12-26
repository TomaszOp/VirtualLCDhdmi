#pragma once

// Version.h - version number of the program (SemVer: MAJOR.MINOR.PATCH). Shown on the boot screen, in the
// console greeting and by the "status" command. Change it only for a release, together with
// CHANGELOG.md and CHANGELOG.PL.md.
// Version.h - numer wersji programu (SemVer: GLOWNA.FUNKCJE.POPRAWKI). Widoczny na ekranie startowym,
// w powitaniu konsoli i w komendzie "status". Zmieniac tylko przy wydaniu, razem z CHANGELOG.md
// i CHANGELOG.PL.md.
//
// PATCH - bug fixes only; MINOR - new features, old settings and wiring still work;
// MAJOR - the user has to change something (other pins, saved settings lost).
// POPRAWKI - tylko poprawki bledow; FUNKCJE - nowe funkcje, stare ustawienia i podlaczenie dzialaja dalej;
// GLOWNA - uzytkownik musi cos zmienic (inne piny, utrata zapisanych ustawien).
//
// Digits and dots only: the number is also drawn with the boot screen font.
// Tylko cyfry i kropki: numer jest tez rysowany fontem ekranu startowego.
#define VLCD_VERSION "1.0.1"

// Repository address, shown at the bottom of the boot screen in every language (the font has only capital
// letters, GitHub ignores the letter case). Up to 52 characters: A-Z, 0-9 and : - . ! /
// Adres repozytorium, widoczny na dole ekranu startowego w kazdym jezyku (font ma tylko wielkie litery,
// GitHub nie rozroznia ich wielkosci). Najwyzej 52 znaki: A-Z, 0-9 oraz : - . ! /
#define VLCD_REPO_URL "github.com/TomaszOp/VirtualLCDhdmi"
