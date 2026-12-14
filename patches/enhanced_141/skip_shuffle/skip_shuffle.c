/* Skip When Shuffling (mhit + 0xA5 -> track + 0xA6 bit 1) across all Shuffle: Songs paths.
 * Zero .data, zero .bss, zero .rodata, zero div/BLX/Thumb.
 */

#include "../common/fw_addrs.h"
typedef unsigned char u8;
typedef unsigned int u32;

#define WORD(p, o) (*(volatile u32 *)((u8 *)(p) + (o)))
#define BYTE(p, o) (*(volatile u8 *)((u8 *)(p) + (o)))
#define CALL(a, t) ((t)(a))

#define FW_ITEM_ELIG      CALL(FW_A_000A4D28, int (*)(u8 *))
#define FW_FIND_NEXT_ITEM CALL(FW_A_000A2598, u8 *(*)(u8 *, u8 *, u32, u32))

extern int skip_shuffle_stock_elig(u8 *item);

int skip_shuffle_elig_hook(u8 *item) {
    if (skip_shuffle_stock_elig(item) == 0)
        return 0;
    if (!item)
        return 1;
    u8 *pl = (u8 *)WORD(item, 0x00u);
    if (!pl || (BYTE(pl, 0xE4u) & 1u) == 0u)
        return 1;
    u8 *app = (u8 *)WORD(pl, 0x08u);
    if (!app || BYTE(app, 0x92u) != 0u)
        return 1;
    u8 *audio = (u8 *)WORD(app, 0x04u);
    if (audio && BYTE(audio, 0x233u) != 0u)
        return 1;
    u8 *trk = (u8 *)WORD(item, 0x20u);
    if (trk && (BYTE(trk, 0xA6u) & 0x02u) != 0u && (BYTE(item, 0x1Du) & 0x80u) == 0u)
        return 0;
    return 1;
}

u8 *skip_shuffle_pick_initial(u8 *audio, u8 *queue, u8 *cand) {
    if (!audio || !queue || !cand)
        return cand;
    if (FW_ITEM_ELIG(cand) != 0)
        return cand;
    u8 *next = FW_FIND_NEXT_ITEM(audio, queue, WORD(cand, 0x10u), 0u);
    return next ? next : cand;
}
