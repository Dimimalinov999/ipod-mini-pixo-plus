/* Toggleable Hold MENU setting ("Home" vs. stock "Light") for iPod Mini 1.4.1.
 *
 * Persists in prefs[0xB43] bit 1 (0x02), coexisting with header_battery bit 0 (0x01):
 *   bit 1 == 0 (factory/reset default): Home  (Str 0x610C)
 *   bit 1 == 1:                         Light (Str 0x610D, stock backlight toggle)
 *
 * Property ID / Settings Menu 0x278D row: 0x610B ("Hold Menu")
 */
#include "../common/fw_addrs.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define WORD(base, off) (*(volatile u32 *)((u32)(base) + (off)))
#define CALL(addr, type) ((type)(addr))

#define HM_PROP_ID       0x610Bu
#define HM_STR_HOME      0x610Cu
#define HM_STR_LIGHT     0x610Du
#define STOCK_CMD_TOGGLE 0x283Fu
#define TAG_PRID         0x70724944u
#define TAG_WILDCARD     0x2A2A2A2Au
#define PREFS_HM_OFF     0x0B43u

volatile u32 g_hold_menu_mode;

static void hm_notify_settings_prop(u8 *settings, u32 prop) {
    u32 vt = WORD(settings, 0u);
    if (!vt) return;
    CALL(vt + WORD(vt, 0x48u), void (*)(u8 *, u32, u32))(settings, TAG_WILDCARD, prop);
}

void hold_menu_sync_prefs(u8 *prefs) {
    g_hold_menu_mode = prefs ? (((u32)prefs[PREFS_HM_OFF] >> 1) & 1u) : 0u;
}

void hold_menu_reset_prefs(void) {
    g_hold_menu_mode = 0u;
}

u32 hold_menu_get(u8 *settings) {
    u8 *bridge = settings ? (u8 *)WORD(settings, 0x58u) : (u8 *)0;
    u8 *prefs = bridge ? (u8 *)WORD(bridge, 0x00u) : (u8 *)0;
    u32 mode = prefs ? (((u32)prefs[PREFS_HM_OFF] >> 1) & 1u) : (g_hold_menu_mode & 1u);
    return mode ? HM_STR_LIGHT : HM_STR_HOME;
}

int hold_menu_set(u8 *settings, u32 tag, const u16 *val_ptr) {
    u8 *bridge, *prefs;
    u32 old_byte, cur, val, next, new_byte;

    if (!settings || tag != TAG_PRID || !val_ptr)
        return 0;
    bridge = (u8 *)WORD(settings, 0x58u);
    prefs = bridge ? (u8 *)WORD(bridge, 0x00u) : (u8 *)0;
    if (!prefs)
        return 0;

    old_byte = (u32)prefs[PREFS_HM_OFF];
    cur = (old_byte >> 1) & 1u;
    val = (u32)(*val_ptr);
    if (val == STOCK_CMD_TOGGLE)
        next = cur ^ 1u;
    else if (val == HM_STR_HOME)
        next = 0u;
    else if (val == HM_STR_LIGHT)
        next = 1u;
    else
        return 0;

    new_byte = (old_byte & ~0x02u) | (next << 1);
    g_hold_menu_mode = next;
    if (new_byte != old_byte) {
        prefs[PREFS_HM_OFF] = (u8)new_byte;
        CALL(FW_A_000992B0, void (*)(u8 *))(prefs);
        hm_notify_settings_prop(settings, HM_PROP_ID);
    }
    return 1;
}
