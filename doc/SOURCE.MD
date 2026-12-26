# VirtualLcd HDMI – source files

**English** · [Polski](SOURCE.PL.MD) · back to [README](../README.md)

## Data flow

```
SPI (GPIO 26–29) ──PIO──► DMA ring 32 KB ──► PioSpiCapture::poll (core 1)
                                                │ onCommand / onData / onReset
                                                ▼
                                   VirtualLcd (SpiSink) ──► LcdDriver (MipiDcsDriver…)
                                                                │ writes pixels
                                                                ▼
                                                           FrameBuffer (RGB565, SRAM)
                                                                │ read every line
                                                                ▼
                          HSTX ◄── DMA ◄── HdmiOutput drawLine (interrupt, core 0)
```

Core 0: `setup()/loop()` – HDMI line interrupt, console, LED measurement, tests.
Core 1: `setup1()/loop1()` – SPI capture and decoding only.

## `include/Config.h`, `src/PinCheck.h` – build settings

`Config.h` holds everything that is chosen before the build: `VLCD_LANGUAGE`, `VLCD_BUTTONS` (menu on/off) and in
the namespace `Config` the pins: `kButton…`, `kPin…` (emulator inputs, LED), `kTest…` (self-test sender).
`PinCheck.h` (included by `main.cpp`) checks them with `static_assert`: consecutive SPI pins, odd LED pin, button
pins that exist, are free and different.

## `include/Version.h` – version number, repository address

`VLCD_VERSION` (SemVer, digits and dots only) – the only place with the number. `SerialConsole` shows it on the
boot screen, in the greeting and in `status`. Change it for a release together with [CHANGELOG.md](../CHANGELOG.md).
`VLCD_REPO_URL` – repository address at the bottom of the boot screen, the same in every language.

## `src/main.cpp`

Entry point (arduino-pico). Takes the pins from `include/Config.h` (`kPins`, `kLoopbackPins`) and holds the
global objects (`VirtualLcd`, `SerialConsole`, `ButtonMenu`, `LcdSettings`, `HdmiSettings`).

| Function | Core | Does |
|---|---|---|
| `setup()` | 0 | opens USB serial, loads settings from flash, creates the HDMI object **before** SPI capture (DMA 0–2), starts `VirtualLcd::beginCore0`, applies rotation/scale/border, builds the boot screen, starts HDMI, registers the idle hook for tests, prints the settings, starts the console |
| `loop()` | 0 | `VirtualLcd::loopCore0`, `HdmiOutput::poll`, `SerialConsole::poll`, `ButtonMenu::poll` |
| `setup1()` | 1 | waits for core 0, then `VirtualLcd::beginCore1` (starts PIO + DMA) |
| `loop1()` | 1 | `VirtualLcd::loopCore1` – decoding |

## `src/VirtualLcd.h / .cpp` – class `VirtualLcd`

The central object. Implements `SpiSink` (receives the decoded SPI stream), owns the current
controller (`LcdDriver`), the `FrameBuffer`, `PioSpiCapture`, `Backlight` and the test objects.
`kDrivers[]` in the .cpp is the **controller registry** (name, factory, panel list).

| Member | Does |
|---|---|
| `beginCore0(config)` | reserves the frame buffer for the largest controller, selects the configured controller (falls back to the first), starts LED measurement, sets test pins |
| `loopCore0()` | LED measurement, runs pending loopback test / demo |
| `beginCore1()` / `loopCore1()` | start capture / decode + service requests from core 0 (in RAM) |
| `selectDriver(name, res)` | change controller/resolution; done by core 1 between data chunks (request + wait), so the hot path needs no lock |
| `driverCount/driverName/panelCount/panel/findPanel` | static access to the registry (console, wizard, boot screen) |
| `status()` | snapshot: controller, panel, display on/inverted, backlight, command counters, capture statistics |
| `takeDirty`, `copyView`, `copyRegion` | changed area / copying pixels (loopback verification) |
| `frameBuffer()`, `currentPanel()`, `frameBusy()`, `driverSeq()` | for HDMI: direct buffer access, "buffer is being resized" flag, change counter |
| `runTestPattern()` | asks the controller to draw its test image |
| `onReset/onCommand/onData` | `SpiSink` – forward to the controller (core 1, RAM) |

## `src/FrameBuffer.h / .cpp` – classes `Rect`, `FrameBuffer`

RGB565 image of the controller memory in SRAM. `reserve()` allocates once (avoids heap
fragmentation when switching controllers), `begin(w, h)` sets size and clears, `setPixel/row/fill`
write pixels, `markDirty/markAllDirty/takeDirty` track the changed rectangle under a critical
section shared by both cores.

## `src/Backlight.h / .cpp` – class `Backlight`

Measures the duty cycle of the display's LED pin with a PWM slice counter in "B high" mode
(pin must be an odd GPIO). `begin(pin)`, `poll()` every 50 ms, `measured()` = 0–100 %.
Shown in `status`; not yet applied to the HDMI image.

## `src/Settings.h / .cpp` – `LcdSettings`, `HdmiSettings`, namespace `Settings`

Settings structures and their storage in LittleFS (`/lcd.bin`, `/hdmi.bin`, header magic "VLCD" +
struct size – a different struct version means defaults). `loadLcd/saveLcd/loadHdmi/saveHdmi`.
`LcdSettings`: controller, resolution, rotation, scale, ignore backlight. `HdmiSettings`: mode
640/720, border colour, zoom 1.33, 16:9 aspect correction.

## `src/capture/`

| File | Contents |
|---|---|
| `SpiCapture.h` | interfaces: `SpiSink` (onReset/onCommand/onData), `SpiPins`, `SpiCaptureStats` (bytes, commands, overruns, rxStalls, smRestarts, load…), abstract `SpiCapture` |
| `spi_capture.pio` | PIO program: waits for CS low, then 8× (SCK rising → shift in MOSI + D/C, SCK falling); autopush 16 bits = one SPI byte. 3 instructions per bit (~58 MHz SPI headroom at 240 MHz) |
| `spi_capture.pio.h` | generated by `tools/pioasm.py` – do not edit |
| `PioSpiCapture.h/.cpp` | `PioSpiCapture`: `begin()` configures pins, PIO state machine and DMA channel into a 32 KB ring; `poll()` (core 1, RAM) decodes everything DMA wrote – 64 KB lookup table word → byte, data bytes collected into chunks, command bytes flush data first; watches RST (falling edge → `onReset`), restarts the PIO after a torn byte, re-arms DMA, detects overruns, measures core 1 load |

## `src/drivers/`

| File | Contents |
|---|---|
| `LcdDriver.h` | `PanelSize` (name, size, window offset, round, bgr/inverted overrides) and the abstract `LcdDriver`: `nativeWidth/Height`, `attach(FrameBuffer*)`, `setPanel`, `reset`, `command`, `data`, `displayOn`, `inverted`, `testInit` |
| `MipiDcsDriver.h/.cpp` | `MipiDcsDriver` – common MIPI DCS logic: SWRESET, SLPIN/OUT, INVON/OFF, DISPON/OFF, CASET/RASET window, RAMWR/RAMWRC pixel writes with auto-increment, MADCTL (MY/MX/MV/BGR + panel mirror), COLMOD 16/18 bit (18 bit converted to RGB565), `PanelTraits`; helpers `onParam` (hook for vendor commands), `setScanMirror`, `send`, `testFillRect`, `testPattern` |
| `Ili9341Driver.h` | ILI9341 240×320, BGR, mirror X; handles `0xB6` SS/GS scan direction (LovyanGFX) |
| `Ili9488Driver.h` | ILI9488 320×480, 18-bit colour over SPI (3 bytes/pixel), BGR, mirror X, `0xB6` as ILI9341; frame buffer 300 KB |
| `St7796Driver.h` | ST7796/ST7796S 320×480, 16-bit (COLMOD 0x55, TFT_eSPI) or 18-bit colour, BGR, mirror X, `0xB6` as ILI9341; vendor commands (`0xF0`, `0xE8`, gamma) ignored; same 300 KB buffer as ILI9488 |
| `St7789Driver.h` | ST7789 240×320 memory, IPS (inverted), panels 240×320 … 76×284 with window offsets |
| `Gc9a01Driver.h` | GC9A01 240×240 round, BGR, mirror X, IPS, `0xB6` as ILI9341 |
| `St7735Base.h` | common ST7735: memory 132×162, mirror X+Y, panels 128×160, 128×128, 80×160 (per-panel BGR/IPS) |
| `St7735Driver.h`, `St7735RDriver.h`, `St7735SDriver.h` | chip variants – only the name differs (their init sequences differ in the test profiles) |

## `src/hdmi/HdmiOutput.h / .cpp` – class `HdmiOutput` (static)

HDMI through Adafruit DVI HSTX in `DVHSTXScanline` mode – no 640×480 frame buffer.

| Member | Does |
|---|---|
| `create(width)` | constructs `DVHSTXScanline` (640 → 640×480, 720 → 720×480); claims DMA 0–2 – call first |
| `begin(lcd)` | starts HSTX with the line callback on the current core (0) |
| `setRotation/setScale/setBorder/setZoom/setAspect` | view settings, applied by `poll()`; `setZoom` = zoom 1.33 (image ×4/3 in both axes, skipped when it does not fit); `setAspect` = 16:9 correction (image ×3/4 horizontally). Non-integer factors use nearest neighbour with a 16.16 step (`xStep`/`yStep`) |
| `poll()` | core 0: on controller/panel/settings/display-on/inversion change recomputes the `Geometry` (start pointer, X/Y steps for rotation, scale, offsets) into the inactive copy and swaps the pointer; ends the boot screen on the first SPI bytes |
| `splashTextInverse/splashFill/setMenu` | button menu in the same bitmap: highlighted row, scroll bar, showing the menu (SPI data does not hide it) |
| `splashClear/splashText/setWaiting/waiting` | boot screen "CZEKAM NA SYGNAL" / "WAITING FOR SIGNAL": 1-bit 320×140 bitmap shown 2×, Font5x7 text |
| `width/height/frameCount/activeScale/activeZoom/takeMaxLineUs` | information for `status` |
| `drawLine` (internal, RAM, interrupt) | builds one output line: border, pixels read along the rotated row with integer scaling (32-bit writes), XOR for inversion; repeats the cached line when scale ≥ 2; measures the time with SysTick |

## `src/console/SerialConsole.h / .cpp` – class `SerialConsole`

USB serial console: echo, Backspace, prompt `> `. `poll()` reads characters, `execute()` runs
commands (`status`, `drivers`, `driver`, `rot`, `scale`, `border`, `zoom`, `aspect`, `backlight`, `mode`, `save`,
`pattern`, `test`, `demo`, `reboot`, `show`, `config`). The **`config` wizard** prints
the questions and reads the answers; the questions themselves are in `ConfigWizard`.
`printConfig()` prints settings (boot, `show`), `buildSplash()` fills the HDMI boot screen
(version from `Version.h` under the title; the pin line shows the GPIO numbers from `Config.h`).

## `src/ConfigWizard.h / .cpp` – class `ConfigWizard`

The settings questions without texts, shared by the console and the button menu: steps (driver → resolution →
rotation → scale → backlight → mode → zoom → aspect → border → finish) working on a copy of the settings.
`start()`, `optionCount()`, `currentOption()`, `choose()`, `keep()`, `chooseBorder()`, `back()`, `stop()`;
`apply()` applies the settings and optionally saves them.

## `src/menu/ButtonMenu.h / .cpp` – class `ButtonMenu`

Settings menu on HDMI with the buttons UP, DOWN, OK; compiled only with `VLCD_BUTTONS 1`. `poll()` (core 0) debounces
the buttons (20 ms), recognises a 1 s hold of OK and repeats UP/DOWN; `draw()` draws the question, the list (double
size when it fits, scrolled when longer than 8 rows) and the summary; `apply()` shows the result. Closes after a
minute without buttons and when the console wizard starts; opening it aborts the console wizard.

## `src/test/`

| File | Contents |
|---|---|
| `SpiLcdMaster.h/.cpp` | `LoopbackPins`, `LcdInitCmd`, `LcdProfile` (init sequences copied from Adafruit libraries / TFT_eSPI for ILI9488 and ST7796 + MADCTL for rotation 0/1, `kProfiles[]`, `bytesPerPixel` 2/3), `SpiLcdMaster` – hardware SPI master imitating an LCD library: `open/close`, `hardwareReset`, `init`, `command`, `data`, `window`, `fillRect`, `pushPixels`, `pushImage`; `setIdleHook/idle/waitMs` keep the console alive during tests |
| `LoopbackTester.h/.cpp` | `LoopbackTester`: `checkWires()` toggles each wire and checks the input; `start("DRV[/RES][@MHz]"\|"all")`, `runPending()` sends a known image at 10/20/40 MHz, then `verify()` compares the frame buffer pixel by pixel, checks rotation (MADCTL), byte count, display state |
| `DemoSender.h/.cpp` | `DemoSender`: animated demo over the self-test wiring – random rectangles, coloured texts, a 5 s sprite clock (like TFT_eSPI sprites) |
| `TestLog.h/.cpp` | `TestLog`: one test at a time (`begin/end`), `log()` prints `[test] …` to the console and keeps the text |
| `Font5x7.h` | 5×7 font (space, digits, A–Z, `: - . ! /`) – demo and the HDMI boot screen |

## `src/lang/` – language versions

Every text printed on the console or drawn on the screen is a `TXT_…` macro, so `printf` format
checks and string-literal joining still work. The language is chosen at build time by
`VLCD_LANGUAGE` in `include/Config.h` (`VLCD_LANG_PL`, `_EN`, `_DE`, `_FR`, `_ES`, `_CS`, `_RU`).

| File | Contents |
|---|---|
| `Lang.h` | the only header the code includes; numbers the languages (`VLCD_LANG_XX`) and picks `lang_xx.h` for `VLCD_LANGUAGE` (one `#elif` per language); `#error` for an unknown language |
| `lang_pl.h` | Polish texts |
| `lang_en.h` | English texts |
| `lang_de.h`, `lang_fr.h`, `lang_es.h`, `lang_cs.h` | German, French, Spanish, Czech texts (ASCII, no diacritics) |
| `lang_ru.h` | Russian texts: console in Cyrillic (UTF-8), screen texts transliterated |

Groups of names: `TXT_MAIN_*`, `TXT_VLCD_*`, `TXT_CAPTURE_*` … (start-up and module messages),
`TXT_HELP`, `TXT_CFG_*` (`show`), `TXT_WIZ_*` (`config` wizard), `TXT_CMD_*` (command replies),
`TXT_STATUS_*`, `TXT_TEST_*` / `TXT_DEMO_*` (`[test]` log), `TXT_SPLASH_*` (HDMI boot screen), `TXT_MENU_*` (button menu),
`TXT_LCD_*` (demo texts drawn on the LCD). Screen texts may use only the 5×7 font characters;
console texts ASCII (Russian: UTF-8 Cyrillic; `TestLog` and the wire-check line have larger buffers for it). Adding a language: copy `lang_en.h` to `lang_xx.h`, translate, add its number
and one `#elif` line in `Lang.h`, set `VLCD_LANGUAGE` to `VLCD_LANG_XX`.

## Other files

| File | Contents |
|---|---|
| `platformio.ini` | board, arduino-pico core, `f_cpu = 150 MHz` (library requirement), LittleFS 64 KB, library dependency, pioasm script |
| `tools/pioasm.py` | pre-build script: regenerates `*.pio.h` from `*.pio` when changed |
