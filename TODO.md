# sdlelectron to-do

## Roadmap (2026-12-30)

- [x] Lift the 192-byte media path limit in the core and glue. (Done 2026-12-30: `ELK_PATH_MAX` = 1024 on desktop/host builds in `esp32electron` and `sdlelectron`, keeping 192 on ESP32 boards.)
- [ ] Polish `.ssd` / `.dsd` write-protect and formatting behaviour.
- [x] Add Plus 1 printer output (`$FC71` -> `PRINTER.TXT` in `~/sdlemu/electron/` or `ELK_PRINTER`, done 2026-12-30).
- [ ] Add Plus 1 analogue joystick option.
