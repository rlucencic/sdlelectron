# sdlelectron: the Acorn Electron on Linux and macOS through SDL 3

esp32electron's Electron (`../esp32electron/components/electron`,
platform independent) on the sdlemu runtime (`../sdlemu`, its CLAUDE.md:
the workflow, the Pi, the lessons), the 6502 esp32emu's (`m6502`, with
its slow pages: `M6502_SLOW_PAGES`, as esp32electron's
`CONFIG_M6502_SLOW_PAGES`). The machine's own behaviour, lessons and tests
are esp32electron's CLAUDE.md; this project is the glue.

## Layout

| Path | What |
|---|---|
| `src/main.c` | The Electron as an `emu_machine_t`: esp32electron's `main/main.c` through `../sdlemu/tools/port_glue.py` and `port_finish.py`, then by hand: the ROM messages name `~/sdlemu/electron/roms`, the tape's path buffer as long as the core's (192), `shutdown()` writes the disks and a recording tape back |
| `src/keymap.c`, `src/settings.c` | esp32electron's, through `port_glue.py` (`emu/log.h`, `emu/nvs.h`: section `elk`) |
| `src/rom_store.c` | By hand: `os_basic.ic2`, `adfs.rom`, `plus1.rom`, `acpdfs.rom` in `~/sdlemu/electron/roms/` (`emu_rom_read()`), esp32electron's header checks |
| `CMakeLists.txt` | The core's sources globbed (`CONFIGURE_DEPENDS`); `M6502_SLOW_PAGES`, not the host build's test hooks (`M6502_HOST_HOOK`, `ELK_HOST_HOOK`); zlib for gzip UEFs (the boards: miniz) |

Keep `src/main.c` in step with esp32electron's `main/main.c` (sdlemu's
CLAUDE.md, "Following the siblings").

## Build, run, check

```sh
../sdlemu/tools/pi.sh sdlelectron build
../sdlemu/tools/pi.sh sdlelectron headless     # or run: the window here
../sdlemu/tools/console.sh i 'T PRINT 2+2\n'
../sdlemu/tools/pi.sh sdlelectron shot out.png
```

Console: the runtime's (`h`) and esp32electron's: `k <n>` tap matrix key
n (column * 4 + row: 6 RETURN, 3 SPACE, 52 ESCAPE), `K <n> 0|1`, `T
<text>` (`\n` RETURN; leading spaces dropped), `B` BREAK, `W` rewind the
tape.

The web API's drives count from 1: 1 Tape, 2 Drive 0, 3 Drive 1, 4
Cartridge SK1, 5 SK2. `/api/new?size=` makes a blank: 327680 an ADFS M
disk (`.adf`), 204800 a DFS `.ssd`, 12 a recording tape (`.rec.uef`). A
cartridge put in while the machine runs starts at the next reset
(`POST /api/reset`).

Checked on the Pi (2026-11-29, headless, a scratch data folder and
settings file):
- MOS 1.00 and BASIC II at 50 frames a second, ~1% of a core, warp ~200
  times real time; `PRINT 2+2`: 4; the machine card's rows.
- Plus 3: a blank ADFS M disk from the web API in Drive 0; `*CAT` (empty),
  a program saved, `*CAT` listed it; in a new process (the disk
  remembered) `*CAT` and `CHAIN "HELLO"` ran it.
- ACP DFS: a blank `.ssd`, a program saved and catalogued, run in a new
  process.
- Tape: TOSEC's Chuckie Egg (a gzip UEF) with fast leaders, `CHAIN ""`
  (warp through the tape): its attract mode; a blank recording tape took
  `SAVE "TAPEHI"` (RECORD then RETURN), and in a new process `CHAIN ""`
  loaded and ran it.
- Plus 1: Hopper's cartridge in SK1, a reset: its title.

Not yet: the window by hand, the keyboard by hand, sound heard, the disk
offer (a disk for the other disk system), split `[lorom]`/`[uprom]`
cartridges, more software.
