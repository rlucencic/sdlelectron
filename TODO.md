# sdlelectron to-do

## Roadmap (2026-12-30)

- [x] Lift the 192-byte media path limit in the core and glue. (Done 2026-12-30: `ELK_PATH_MAX` = 1024 on desktop/host builds in `esp32electron` and `sdlelectron`, keeping 192 on ESP32 boards.)
- [x] Polish `.ssd` / `.dsd` write-protect and formatting behaviour. (Done 2026-12-30: hardened FM Write Track sync/bounds/write-protect checks and trimmed `.ssd`/`.dsd` capacity rounding in `esp32electron/plus3.c`.)
- [x] Add Plus 1 printer output (`$FC71` -> `PRINTER.TXT` in `~/sdlemu/electron/` or `ELK_PRINTER`, done 2026-12-30).
- [x] Add Plus 1 analogue joystick option. (Done 2026-12-30: Plus 1 ADC0844 `$FC70` 4-channel conversion + `$FC72` fire buttons 1/2 in `esp32electron`; live `Joystick` choice `Keyboard` / `Plus 1 analogue` in `sdlelectron`.)
