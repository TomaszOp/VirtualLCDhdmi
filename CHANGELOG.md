# Changelog

**English** · [Polski](CHANGELOG.PL.md) · back to [README](README.md)

Version numbers follow [SemVer](https://semver.org/): `MAJOR.MINOR.PATCH`. The current number is in
[`include/Version.h`](include/Version.h).

## 1.0.1 – 2026-12-26

- Repository address at the bottom of the boot screen, the same in every language (`VLCD_REPO_URL` in `include/Version.h`).
- Boot screen and button menu moved up by 20 pixels to make room for the address.

## 1.0.0 – 2026-12-26

First numbered version.

- Emulated SPI LCD controllers: ILI9341, ILI9488, ST7796, ST7789, GC9A01, ST7735 / ST7735R / ST7735S.
- HDMI output 640×480 or 720×480 at 60 Hz: scale 1–4× or fit, zoom 1.33×, rotation, 16:9 aspect correction,
  border colour.
- Boot screen with the version number, settings and GPIO numbers from `include/Config.h`.
- USB serial console (version number in the greeting and in `status`) with the step-by-step `config` wizard; settings stored in flash.
- Optional settings menu on the screen, operated with three buttons.
- Console and screen texts in 7 languages: Polish, English, German, French, Spanish, Czech, Russian.
- Language, buttons and pins are set in one file, `include/Config.h`; wrong pins stop the build with a message.
- Loopback self-test and demo.
