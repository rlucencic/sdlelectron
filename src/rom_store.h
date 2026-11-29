#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The Electron's ROMs: files in the machine's roms/ folder (emu_rom_read(),
 * ~/sdlemu/electron/roms), named as in esp32electron's roms/.
 */
typedef enum { ROM_OS_BASIC, ROM_ADFS, ROM_PLUS1, ROM_DFS, ROM_COUNT } rom_id_t;

const char *rom_store_name(rom_id_t id);    /* "os_basic.ic2" */
uint32_t rom_store_size(rom_id_t id);       /* 32 KB, ADFS's 16 */

/* The ROM into buf (rom_store_size() bytes); false if there's none */
bool rom_store_load(rom_id_t id, uint8_t *buf);
