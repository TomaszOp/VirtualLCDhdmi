# VirtualLcd HDMI – adding a new LCD controller

**English** · [Polski](NEW_LCD.PL.MD) · back to [README](../README.md)

Most SPI LCD controllers (ILI9xxx, ST77xx, GC9xxx, HX8357…) speak **MIPI DCS**: CASET/RASET set the
window, RAMWR writes pixels, MADCTL sets rotation/mirroring/BGR, COLMOD the colour depth (16 or
18 bit), INVON/INVOFF, SLPOUT/DISPON. All of this is already handled by `MipiDcsDriver`, so a new
controller is usually one small header file.

1. **Create `src/drivers/XxxDriver.h`** – copy the closest existing one (e.g. `St7789Driver.h`):
   - `kName` – the name used in the console, the wizard, saved settings and test profiles
     (max. 15 characters);
   - `kPanels[]` – panel sizes sold with this controller: `{"name", width, height, x, y}` where
     `x, y` is the offset of the visible window in controller memory (libraries call it
     colstart/rowstart). The first entry is the default. Optional fields: `round` (round mask),
     `bgr`, `inverted` (per-panel overrides, as in ST7735);
   - the constructor passes `PanelTraits` to `MipiDcsDriver`: memory size in native orientation
     (`width`, `height`), `bgr` (panel is BGR), `mirrorX`/`mirrorY` (panel mounted mirrored – compare
     with what Adafruit/TFT_eSPI send in MADCTL for rotation 0), `inverted` (IPS panel that needs INVON
     for normal colours);
   - `testInit()` – the minimal start sequence + `testPattern(panel)` (used by the `pattern` command).
2. **Vendor-specific commands** – unknown commands and their parameters are ignored, which is fine
   for gamma/power settings. If a command changes the picture (e.g. ILI9341 `0xB6` scan direction),
   override `onParam(cmd, index, value)` and call `setScanMirror()` or your own logic
   (see `Ili9341Driver.h`).
3. **Register the controller** in `src/VirtualLcd.cpp` – `#include` the header and add a line to
   `kDrivers[]`. That's all for the console: `drivers`, `driver`, the `config` wizard and the
   boot screen read this list.
4. **Loopback test profile** in `src/test/SpiLcdMaster.cpp` – an init sequence copied from a popular
   library (`LcdInitCmd` array: command, parameter count, parameters, delay ms) and an entry in
   `kProfiles[]` with memory size and the MADCTL values the library uses for rotation 0 and 1.
   Without a profile the controller still works, only `test`/`demo` cannot send to it.
5. **Memory** – the frame buffer is allocated once for the largest controller in `kDrivers`
   (`width × height × 2` bytes). 320×480 (ILI9488) = 300 KB fits in the 520 KB SRAM
   (about 70 KB heap stays free); larger panels do not fit.
6. **18-bit colour** (COLMOD 0x66, 3 bytes per pixel – e.g. ILI9488 over SPI) is already converted
   to RGB565 by `MipiDcsDriver` (fast path too); set `bytesPerPixel = 3` in the test profile.
7. **Test**: build, then `drivers` (is it listed?), `driver XXX`, `pattern` (image on the TV),
   `test XXX` and `test XXX@40` with the [self-test wiring](../README.md#wiring-reference-board) (0 bad pixels, rotation OK, byte count OK),
   finally the real microcontroller with its library. Watch `status`: `overruns` must stay 0.
