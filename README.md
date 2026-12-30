<h1 align="center">sdlelectron</h1>

<p align="center">
  <b>An Acorn Electron in an SDL 3 window on Linux or macOS.</b><br>
  6502A with the ULA's timing, MOS 1.00 and BBC BASIC II, UEF tapes, the Plus 3's ADFS disks,
  the ACP 1770 DFS and the Plus 1's cartridges.
</p>

<p align="center">
  <img alt="Raspberry Pi 5" src="https://img.shields.io/badge/Raspberry%20Pi-5-c51a4a">
  <img alt="Linux arm64 and amd64" src="https://img.shields.io/badge/Linux-arm64%20%7C%20amd64-333">
  <img alt="macOS arm64" src="https://img.shields.io/badge/macOS-arm64-333">
  <img alt="SDL 3" src="https://img.shields.io/badge/SDL-3-1d4ed8">
  <img alt="6502" src="https://img.shields.io/badge/CPU-6502A-555">
  <img alt="MIT licence" src="https://img.shields.io/badge/licence-MIT-green">
</p>

<p align="center">
  <b>Work in progress:</b> not everything has been tested, and games and demos may or may not
  work satisfactorily.
</p>

<p align="center">
  <img alt="Chuckie Egg, loaded from its UEF tape: the hen house, the ladders and the eggs" src="docs/images/chuckie-egg.png" width="49%">
  <img alt="Hopper's title from its Plus 1 cartridge: Acornsoft in large letters" src="docs/images/hopper.png" width="49%">
  <br>
  <img alt="ADFS on the Plus 3: the catalogue of a disk with HELLO on it, and the program run: HELLO FROM ADFS" src="docs/images/adfs.png" width="49%">
  <img alt="The setup screen in the window: Disk system Off, Plus 3 or ACP DFS, Tape speed Real time or Fast leaders, the sound, Media and Start" src="docs/images/setup.png" width="49%">
  <br>
  <sub>Chuckie Egg from tape; Hopper from a Plus 1 cartridge; a program saved on an ADFS disk
  and run from it after a restart; the setup screen.</sub>
</p>

sdlelectron runs [esp32electron](https://github.com/rlucencic/esp32electron)'s Acorn Electron on 64-bit Linux (arm64 and amd64) and Apple Silicon macOS. SDL 3 provides the window, sound and input. The machine is the
same code as on the ESP32 boards: esp32electron's platform-independent core and
[esp32emu](https://github.com/rlucencic/esp32emu)'s 6502 core, on
[sdlemu](https://github.com/rlucencic/sdlemu), the family's desktop runtime: a setup
screen in the window, sound, the host's keyboard, a web page on your network and a
console.

It belongs to the SDL desktop family of the ESP32 emulators:
[sdlzx](https://github.com/rlucencic/sdlzx) (ZX Spectrum),
[sdlcpc](https://github.com/rlucencic/sdlcpc) (Amstrad CPC),
[sdlcbm](https://github.com/rlucencic/sdlcbm) (Commodore 64 and 128),
[sdlcoco](https://github.com/rlucencic/sdlcoco) (Tandy Color Computer 2 and 3),
[sdlgs](https://github.com/rlucencic/sdlgs) (Apple IIGS),
[sdlmsx](https://github.com/rlucencic/sdlmsx) (MSX1 and MSX2),
[sdlxl](https://github.com/rlucencic/sdlxl) (Atari 800XL and 130XE),
[sdlste](https://github.com/rlucencic/sdlste) (Atari STE),
[sdlpc](https://github.com/rlucencic/sdlpc) (IBM PC/XT and PC/AT),
[sdlmac](https://github.com/rlucencic/sdlmac) (Macintosh Plus, SE, Classic),
[sdlmac2](https://github.com/rlucencic/sdlmac2) (Macintosh LC and II),
[sdlmac3](https://github.com/rlucencic/sdlmac3) (Macintosh LC II and LC III),
[sdlarc](https://github.com/rlucencic/sdlarc) (Acorn Archimedes),
[sdlami](https://github.com/rlucencic/sdlami) (Amiga 500, 2000, 600, 1200),
[sdlql](https://github.com/rlucencic/sdlql) (Sinclair QL),
[sdloric](https://github.com/rlucencic/sdloric) (Oric Atmos),
[sdlcoupe](https://github.com/rlucencic/sdlcoupe) (SAM Coupé),
[sdlpcw](https://github.com/rlucencic/sdlpcw) (Amstrad PCW).

## Features

**The machine**
- The 6502A as the ULA runs it: ROM at 2 MHz, RAM at 1 MHz, and in modes 0-3 no RAM access
  while the ULA reads a line of the screen, so programs run at an Electron's speed. Full speed
  on the Pi 5 with about 1% of one core
- MOS 1.00 and BBC BASIC II, 32 KB of RAM
- Screen modes 0-6 (640 × 256 in two colours down to 160 × 256 in sixteen), the palette, the
  MOS's flashing colours, hardware scrolling
- The ULA's sound: its square wave, at the MOS's pitches

**Tapes, disks and cartridges**
- **Cassettes** from UEF images, raw or gzip-compressed (the TOSEC sets' are): `LOAD`,
  `CHAIN`, `*RUN`. **Fast leaders** shortens the silences and carrier tones, keeping the data
  at tape speed; **Real time** for software that depends on the tape's timing
- **Blank recording tapes** (`.rec.uef`) take BASIC's `SAVE` and `*SAVE`; imported tapes stay
  read-only
- **Acorn Plus 3**: the original ADFS ROM, a WD1770 and two writable floppy drives; new
  formatted ADFS S, M and L disks from the setup screen or the web page
- **ACP 1770 DFS**: writable 40- and 80-track `.ssd` and `.dsd` images
- **Plus 1**: two cartridge sockets for ROM images (`.rom`, `.bin`), with the optional
  Expansion 1.00 ROM
- A disk for the other disk system offers to switch to it

**Around it**
- **A window** of its own on the Pi's desktop (X11 or Wayland), resizable, full screen
  with Ctrl+Alt+F; the picture in the Electron's shape (640 × 256 on a 4:3 screen), smoothly
  scaled
- **Setup screen** in the window, first thing at start and any time with Ctrl+Alt+M:
  the disk system, the tape speed, the sound's volume, the tape, drives and cartridges (insert,
  eject, new blank ones), Start / Back / Restart, Reset
- **The computer's keyboard**: symbolic US / Apple ISO mapping (typed characters match the Electron)
- **Web page** at `http://<the Pi>:8080/`: drop images (or ZIP files) onto it, insert them,
  make blank ones, and watch the machine and its drives live
- **Sound** through SDL (PipeWire, PulseAudio or ALSA), the machine paced by the clock
- **Console** on the terminal and on `127.0.0.1:6400`: keys, typing, media, screenshots

## Getting started

### 1. What you need

- 64-bit Linux (including Raspberry Pi 5), Apple Silicon macOS, or Windows x64 or ARM64
  (Visual Studio's C compiler) with SDL 3.4 or newer and zlib. See [desktop build dependencies](https://github.com/rlucencic/sdlemu#building).
- [esp32emu](https://github.com/rlucencic/esp32emu), [sdlemu](https://github.com/rlucencic/sdlemu)
  and [esp32electron](https://github.com/rlucencic/esp32electron), cloned next to this project
- The ROMs (below)

### 2. Build

```sh
git clone https://github.com/rlucencic/esp32emu.git
git clone https://github.com/rlucencic/sdlemu.git
git clone https://github.com/rlucencic/esp32electron.git
git clone https://github.com/rlucencic/sdlelectron.git && cd sdlelectron
cmake -S . -B build -G Ninja && cmake --build build
```

### 3. ROMs

In the data folder's `electron/roms/` (`~/sdlemu/electron/roms`), named as in esp32electron's
[roms/README.md](https://github.com/rlucencic/esp32electron/blob/main/roms/README.md), which says
where to get them: `os_basic.ic2` (MOS 1.00 and BASIC II) for the machine, `adfs.rom` for the
Plus 3, `acpdfs.rom` for the ACP DFS, `plus1.rom` for the Plus 1's Expansion ROM. Not part of
this repository.

### 4. First start

1. `build/sdlelectron`: the setup screen opens in a window.
2. Choose the disk system and click **Start**: BASIC's prompt.
3. Put tapes, disks and cartridges into `~/sdlemu/electron/`, drop them on the window or the
   web page, and insert them on the setup screen's **Media** page. A tape: `CHAIN ""`.

## Using it

| To | Do |
|---|---|
| Get back to the setup screen | Ctrl+Alt+M (the machine waits meanwhile) |
| Full screen | Ctrl+Alt+F |
| Run as fast as it goes (warp) | Ctrl+Alt+W, again for real speed: a tape in seconds |
| Take a screenshot | Ctrl+Alt+S (into `~/sdlemu/screenshots`), or the console's `s` |
| Insert a tape, disk or cartridge | The setup screen's **Media** page, drop it on the window or the web page, or name it on the command line: `build/sdlelectron game.uef` |
| Start straight into the machine | `build/sdlelectron -S`, with the setup screen's rows as `--choice`: `build/sdlelectron -S --choice "Disk system=Plus 3"` |

Media live in `~/sdlemu/electron/`, settings in `~/.config/sdlemu/settings.ini`; the inserted
media are remembered across starts. `build/sdlelectron --help` lists the options.

Keyboard, symbolic (US / Apple ISO layout): typed letters, digits and symbols match the
Electron's characters. Tab and Alt are FUNC, F1-F9 are f1-f9 and F10 is f0, Caps Lock is
CAPS LK, End is COPY, Pause or F12 is BREAK. A gamepad gives keys: the d-pad or the left stick
the cursor keys, A and X SPACE, B, Y and Start RETURN, Back ESCAPE.

## How it works

```mermaid
flowchart LR
  subgraph emu [Emulation thread]
    EMU["Emulation<br>6502A · ULA · cassette<br>Plus 3 / ACP DFS · Plus 1"]
  end
  subgraph main [Main thread]
    WIN["Window · setup screen<br>SDL 3"]
  end
  subgraph others [Other threads]
    WEB[Web page :8080]
    CON[Console :6400]
  end
  EMU -- picture --> WIN
  EMU -- sound --> SND[SDL audio]
  WIN -- keys --> EMU
  DATA[("~/sdlemu<br>electron · electron/roms")]
  EMU <--> DATA
  WEB <--> DATA
```

- **[esp32electron](https://github.com/rlucencic/esp32electron)'s `components/electron`**: the
  Electron, platform independent: the same code runs on the ESP32 boards.
- **`src/`**: the glue, esp32electron's `main/` ported: memory, ROMs, settings, keyboard map,
  media and status.
- **[sdlemu](https://github.com/rlucencic/sdlemu)**: the window, the setup screen, sound,
  input, the web page, the console, the data folder and the settings.
- **[esp32emu](https://github.com/rlucencic/esp32emu)**: the 6502 core.

## Development

```sh
../sdlemu/tools/pi.sh sdlelectron build   # from another computer: sync to the Pi, build there
../sdlemu/tools/pi.sh sdlelectron run     # its window on this computer (ssh -C -Y)
../sdlemu/tools/pi.sh sdlelectron headless  # no window: drive it through the console
../sdlemu/tools/console.sh i 'T PRINT 2+2\n' 's /tmp/shot.png'
```

`CLAUDE.md` has the details: the layout, how it was ported, the checks; esp32electron's own
`CLAUDE.md` has the machine's.

## Limitations

- Checked on the Pi through its console and screenshots: BASIC, a tape game, a cartridge game,
  saving and loading on ADFS, DFS and a blank tape across restarts. Not yet by hand in the
  window, with the sound heard, or with much software.
- Over X forwarding (`ssh -Y`) every changed picture crosses the network.
- A medium's path must be under 192 bytes (the core's limit).

## Credits

- The 6502 core is esp32emu's own
- The ROMs: Acorn's MOS 1.00 and BBC BASIC II (Sophie Wilson and others), ADFS and the Plus 1's
  Expansion ROM; ACP's 1770 DFS. None of them are part of this repository
- The Electron's hardware as the Acorn Electron Advanced User Guide describes it, corrected
  against real machines by the stardot community; the keyboard's layout as MAME's
  `electron.cpp` (BSD-3-Clause) has it
- [SDL](https://libsdl.org) 3 for the window, the sound and the input

## Licence

[MIT](LICENSE). The ROMs are not covered by it.
