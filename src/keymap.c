/*
 * Symbolic US/macOS keyboard mapping onto the Acorn Electron's matrix.
 *
 * Letters, digits, space, Return, Escape, Delete, cursor keys, F1-F10,
 * Caps Lock, Break (F12/Pause), Copy (Insert/End) and modifiers work as on
 * the Electron; punctuation and shifted digits are translated to the exact
 * Electron key + modifier (plain, SHIFT or CTRL) that produces the same
 * character on a US/Apple ISO keyboard.
 */
#include <string.h>
#include "electron.h"
#include "keymap.h"

#define NONE    0xFF
#define BREAK   0xFE                    /* not a matrix key: the 6502's reset */

enum {
    MOD_PASS = 0,                       /* leave physical Shift/Ctrl/Func as held */
    MOD_PLAIN,                          /* force Shift=up, Ctrl=up */
    MOD_SHIFT,                          /* force Shift=down, Ctrl=up */
    MOD_CTRL,                           /* force Shift=up, Ctrl=down */
    MOD_FUNC,                           /* force Func=down */
    MOD_CAPSLK,                         /* force Shift=down, Func=down */
};

typedef struct {
    uint8_t key, mod;
} keymap_t;

#define PASS(k)     { (k), MOD_PASS }
#define PLAIN(k)    { (k), MOD_PLAIN }
#define SHIFT(k)    { (k), MOD_SHIFT }
#define CTRL(k)     { (k), MOD_CTRL }
#define FUNC(k)     { (k), MOD_FUNC }

static const keymap_t usage_map[0x66] = {
    [0x04] = PASS(ELK_KEY_A), [0x05] = PASS(ELK_KEY_B), [0x06] = PASS(ELK_KEY_C), [0x07] = PASS(ELK_KEY_D),
    [0x08] = PASS(ELK_KEY_E), [0x09] = PASS(ELK_KEY_F), [0x0A] = PASS(ELK_KEY_G), [0x0B] = PASS(ELK_KEY_H),
    [0x0C] = PASS(ELK_KEY_I), [0x0D] = PASS(ELK_KEY_J), [0x0E] = PASS(ELK_KEY_K), [0x0F] = PASS(ELK_KEY_L),
    [0x10] = PASS(ELK_KEY_M), [0x11] = PASS(ELK_KEY_N), [0x12] = PASS(ELK_KEY_O), [0x13] = PASS(ELK_KEY_P),
    [0x14] = PASS(ELK_KEY_Q), [0x15] = PASS(ELK_KEY_R), [0x16] = PASS(ELK_KEY_S), [0x17] = PASS(ELK_KEY_T),
    [0x18] = PASS(ELK_KEY_U), [0x19] = PASS(ELK_KEY_V), [0x1A] = PASS(ELK_KEY_W), [0x1B] = PASS(ELK_KEY_X),
    [0x1C] = PASS(ELK_KEY_Y), [0x1D] = PASS(ELK_KEY_Z),
    [0x1E] = PASS(ELK_KEY_1), [0x1F] = PASS(ELK_KEY_2), [0x20] = PASS(ELK_KEY_3), [0x21] = PASS(ELK_KEY_4),
    [0x22] = PASS(ELK_KEY_5), [0x23] = PASS(ELK_KEY_6), [0x24] = PASS(ELK_KEY_7), [0x25] = PASS(ELK_KEY_8),
    [0x26] = PASS(ELK_KEY_9), [0x27] = PASS(ELK_KEY_0),
    [0x28] = PASS(ELK_KEY_RETURN),
    [0x29] = PASS(ELK_KEY_ESCAPE),
    [0x2A] = PASS(ELK_KEY_DELETE),      /* Backspace */
    [0x2B] = PASS(ELK_KEY_FUNC),        /* Tab */
    [0x2C] = PASS(ELK_KEY_SPACE),
    [0x2D] = PLAIN(ELK_KEY_MINUS),      /* - */
    [0x2E] = SHIFT(ELK_KEY_MINUS),      /* = */
    [0x2F] = SHIFT(ELK_KEY_COPY),       /* [ */
    [0x30] = CTRL(ELK_KEY_COPY),        /* ] */
    [0x31] = CTRL(ELK_KEY_RIGHT),       /* \ */
    [0x32] = CTRL(ELK_KEY_RIGHT),       /* non-US # -> \ */
    [0x33] = PLAIN(ELK_KEY_SEMICOLON),  /* ; */
    [0x34] = SHIFT(ELK_KEY_7),          /* ' */
    [0x35] = SHIFT(ELK_KEY_UP),         /* ` -> £ (0x60 on Electron) */
    [0x36] = PASS(ELK_KEY_COMMA),       /* , (<) */
    [0x37] = PASS(ELK_KEY_PERIOD),      /* . (>) */
    [0x38] = PASS(ELK_KEY_SLASH),       /* / (?) */
    [0x39] = { ELK_KEY_FUNC, MOD_CAPSLK },  /* Caps Lock: CAPS LK */
    [0x3A] = FUNC(ELK_KEY_1), [0x3B] = FUNC(ELK_KEY_2), [0x3C] = FUNC(ELK_KEY_3), [0x3D] = FUNC(ELK_KEY_4),
    [0x3E] = FUNC(ELK_KEY_5), [0x3F] = FUNC(ELK_KEY_6), [0x40] = FUNC(ELK_KEY_7), [0x41] = FUNC(ELK_KEY_8),
    [0x42] = FUNC(ELK_KEY_9), [0x43] = FUNC(ELK_KEY_0), /* F1-F10: f1-f9, f0 */
    [0x45] = { BREAK, MOD_PASS },       /* F12 */
    [0x48] = { BREAK, MOD_PASS },       /* Pause/Break */
    [0x49] = PASS(ELK_KEY_COPY),        /* Insert */
    [0x4C] = PASS(ELK_KEY_DELETE),      /* Delete */
    [0x4D] = PASS(ELK_KEY_COPY),        /* End */
    [0x4F] = PASS(ELK_KEY_RIGHT), [0x50] = PASS(ELK_KEY_LEFT), [0x51] = PASS(ELK_KEY_DOWN), [0x52] = PASS(ELK_KEY_UP),
    [0x54] = PLAIN(ELK_KEY_SLASH),      /* keypad */
    [0x55] = SHIFT(ELK_KEY_COLON),      /* * */
    [0x56] = PLAIN(ELK_KEY_MINUS),      /* - */
    [0x57] = SHIFT(ELK_KEY_SEMICOLON),  /* + */
    [0x58] = PASS(ELK_KEY_RETURN),
    [0x59] = PLAIN(ELK_KEY_1), [0x5A] = PLAIN(ELK_KEY_2), [0x5B] = PLAIN(ELK_KEY_3), [0x5C] = PLAIN(ELK_KEY_4),
    [0x5D] = PLAIN(ELK_KEY_5), [0x5E] = PLAIN(ELK_KEY_6), [0x5F] = PLAIN(ELK_KEY_7), [0x60] = PLAIN(ELK_KEY_8),
    [0x61] = PLAIN(ELK_KEY_9), [0x62] = PLAIN(ELK_KEY_0),
    [0x63] = PLAIN(ELK_KEY_PERIOD),
    [0x64] = SHIFT(ELK_KEY_UP),         /* ISO ` (left of Z) -> £ (0x60 on Electron) */
};

static const keymap_t shifted_map[0x66] = {
    [0x1F] = SHIFT(ELK_KEY_0),          /* @ (Shift+2) */
    [0x23] = SHIFT(ELK_KEY_LEFT),       /* ^ (Shift+6) */
    [0x24] = SHIFT(ELK_KEY_6),          /* & (Shift+7) */
    [0x25] = SHIFT(ELK_KEY_COLON),      /* * (Shift+8) */
    [0x26] = SHIFT(ELK_KEY_8),          /* ( (Shift+9) */
    [0x27] = SHIFT(ELK_KEY_9),          /* ) (Shift+0) */
    [0x2D] = SHIFT(ELK_KEY_DOWN),       /* _ (Shift+-) */
    [0x2E] = SHIFT(ELK_KEY_SEMICOLON),  /* + (Shift+=) */
    [0x2F] = CTRL(ELK_KEY_UP),          /* { (Shift+[) */
    [0x30] = CTRL(ELK_KEY_DOWN),        /* } (Shift+]) */
    [0x31] = SHIFT(ELK_KEY_RIGHT),      /* | (Shift+\) */
    [0x32] = SHIFT(ELK_KEY_RIGHT),      /* | (ISO #) */
    [0x33] = PLAIN(ELK_KEY_COLON),      /* : (Shift+;) */
    [0x34] = SHIFT(ELK_KEY_2),          /* " (Shift+') */
    [0x35] = CTRL(ELK_KEY_LEFT),        /* ~ (Shift+`) */
    [0x64] = CTRL(ELK_KEY_LEFT),        /* ~ (ISO Shift+`) */
};

static bool phys_lshift, phys_rshift, phys_lctrl, phys_rctrl, phys_lalt, phys_ralt;
static bool cur_shift, cur_ctrl, cur_func;
static int force_shift, suppress_shift, force_ctrl, suppress_ctrl, force_func;
static uint8_t s_count[ELK_KEYS];
static keymap_t s_held[256];
static bool s_held_active[256];

static void key_ref(uint8_t key, bool down)
{
    if (key == NONE) {
        return;
    }
    if (key == BREAK) {
        elk_break(down);
        return;
    }
    if (key >= ELK_KEYS) {
        return;
    }
    bool was = s_count[key] > 0;
    s_count[key] = down ? s_count[key] + 1 : s_count[key] ? s_count[key] - 1 : 0;
    bool now = s_count[key] > 0;
    if (was != now) {
        elk_key(key, now);
    }
}

static void sync_mods(void)
{
    bool shift = (force_shift > 0) || ((phys_lshift || phys_rshift) && suppress_shift == 0);
    bool ctrl  = (force_ctrl > 0)  || ((phys_lctrl || phys_rctrl) && suppress_ctrl == 0);
    bool func  = (force_func > 0)  || (phys_lalt || phys_ralt);
    if (shift != cur_shift) {
        cur_shift = shift;
        key_ref(ELK_KEY_SHIFT, shift);
    }
    if (ctrl != cur_ctrl) {
        cur_ctrl = ctrl;
        key_ref(ELK_KEY_CTRL, ctrl);
    }
    if (func != cur_func) {
        cur_func = func;
        key_ref(ELK_KEY_FUNC, func);
    }
}

static void apply_mod(uint8_t mod, int delta)
{
    switch (mod) {
    case MOD_PLAIN:
        suppress_shift += delta;
        suppress_ctrl += delta;
        break;
    case MOD_SHIFT:
        force_shift += delta;
        suppress_ctrl += delta;
        break;
    case MOD_CTRL:
        suppress_shift += delta;
        force_ctrl += delta;
        break;
    case MOD_FUNC:
        force_func += delta;
        break;
    case MOD_CAPSLK:
        force_shift += delta;
        force_func += delta;
        break;
    default:
        break;
    }
}

static bool has_entry(const keymap_t *t, uint8_t usage)
{
    /* ELK_KEY_RIGHT is 0, so check explicitly against 0x4F; all other 0,0 entries are empty */
    return t[usage].key != 0 || t[usage].mod != 0 || usage == 0x4F;
}

void keymap_hid_key(uint8_t usage, bool pressed)
{
    switch (usage) {
    case 0xE0: phys_lctrl  = pressed; sync_mods(); return;
    case 0xE1: phys_lshift = pressed; sync_mods(); return;
    case 0xE2: phys_lalt   = pressed; sync_mods(); return;
    case 0xE4: phys_rctrl  = pressed; sync_mods(); return;
    case 0xE5: phys_rshift = pressed; sync_mods(); return;
    case 0xE6: phys_ralt   = pressed; sync_mods(); return;
    case 0xE3:
    case 0xE7:
        return;
    default:
        break;
    }

    if (pressed) {
        if (s_held_active[usage] || usage >= sizeof(usage_map) / sizeof(usage_map[0])) {
            return;
        }
        bool shift = phys_lshift || phys_rshift;
        bool other = phys_lctrl || phys_rctrl || phys_lalt || phys_ralt;
        keymap_t m = { 0, 0 };
        bool ok = false;
        if (shift && !other && (shifted_map[usage].key != 0 || shifted_map[usage].mod != 0)) {
            m = shifted_map[usage];
            ok = true;
        } else if (has_entry(usage_map, usage)) {
            m = usage_map[usage];
            ok = true;
        }
        if (!ok) {
            return;
        }
        s_held[usage] = m;
        s_held_active[usage] = true;
        apply_mod(m.mod, 1);
        sync_mods();
        key_ref(m.key, true);
    } else {
        if (!s_held_active[usage]) {
            return;
        }
        keymap_t m = s_held[usage];
        s_held_active[usage] = false;
        key_ref(m.key, false);
        apply_mod(m.mod, -1);
        sync_mods();
    }
}
