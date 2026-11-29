#include <stdio.h>
#include <string.h>
#include "emu/emu.h"
#include "rom_store.h"

static const struct {
    const char *name;
    uint32_t size;
} roms[ROM_COUNT] = {
    [ROM_OS_BASIC] = { "os_basic.ic2", 32 * 1024 },
    [ROM_ADFS] = { "adfs.rom", 16 * 1024 },
    [ROM_PLUS1] = { "plus1.rom", 4 * 1024 },
    [ROM_DFS] = { "acpdfs.rom", 16 * 1024 },
};

const char *rom_store_name(rom_id_t id)
{
    return id < ROM_COUNT ? roms[id].name : "";
}

uint32_t rom_store_size(rom_id_t id)
{
    return id < ROM_COUNT ? roms[id].size : 0;
}

/* A paged ROM's header: the type byte at 6 says a service entry (bit 7)
 * or a language (bit 6: BASIC has no service entry), the byte at 7 points
 * at its "\0(C)"
 */
static bool paged_rom(const uint8_t *p)
{
    uint8_t c = p[7];
    return (p[6] & 0xC0) && c < 0xF0 && p[c] == 0 && p[c + 1] == '(' && p[c + 2] == 'C' && p[c + 3] == ')';
}

/* os_basic.ic2: BASIC's header in the first half, the MOS's reset vector
 * ($FFFC) inside the MOS in the second
 */
static bool plausible(rom_id_t id, const uint8_t *p)
{
    if (id != ROM_OS_BASIC) {
        return paged_rom(p);
    }
    uint16_t reset = p[0x7FFC] | (p[0x7FFD] << 8);
    return paged_rom(p) && reset >= 0xC000 && reset < 0xFC00;
}

bool rom_store_load(rom_id_t id, uint8_t *buf)
{
    if (id >= ROM_COUNT) {
        return false;
    }
    uint32_t size = roms[id].size;
    return emu_rom_read(roms[id].name, buf, size) == (long)size && plausible(id, buf);
}
