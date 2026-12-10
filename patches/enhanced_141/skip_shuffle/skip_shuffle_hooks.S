#include "../common/fw_addrs.h"
.syntax unified
.arch armv4t
.arm
.text
.balign 4

/* Call stock FW_ITEM_ELIG body after the hooked push {r4, lr} @ 0x0A4D28. */
.global skip_shuffle_stock_elig
.type skip_shuffle_stock_elig, %function
skip_shuffle_stock_elig:
    push    {r4, lr}
    ldr     pc, =FW_A_000A4D2C
.size skip_shuffle_stock_elig, .-skip_shuffle_stock_elig

/* 1.4.1 play_from_list initial pick @ 0x0A16F0 (orig: movs r5, r0).
 * Live inputs: r0 = cand, r4 = query ([r4] = app, [app, #4] = audio), [sp, #8] = queue.
 * Skips skip_when_shuffling tracks when row == -1 starts shuffled playback.
 */
.global skip_shuffle_pick_hook
.type skip_shuffle_pick_hook, %function
skip_shuffle_pick_hook:
    cmp     r0, #0
    beq     .Lpick_done
    ldr     r1, [sp, #8]
    ldr     r2, [r4, #0]
    cmp     r2, #0
    beq     .Lpick_done
    ldr     r3, [r2, #4]
    mov     r2, r0
    mov     r0, r3
    bl      skip_shuffle_pick_initial
.Lpick_done:
    movs    r5, r0
    ldr     pc, =FW_A_000A16F4
.size skip_shuffle_pick_hook, .-skip_shuffle_pick_hook

#ifndef SKIP_SHUFFLE_WITH_MEDIA_FILTER
/* Standalone mhit_import @ 0x0B05E8 (displaced: strb r0, [r4, #0xa6]).
 * Enforces mhit_hdr_len >= 0xA8 and truthy non-zero mhit + 0xA5 for track + 0xA6 bit 1.
 */
.global skip_shuffle_mhit_hook
.type skip_shuffle_mhit_hook, %function
skip_shuffle_mhit_hook:
    bic     r0, r0, #0x02
    ldr     r1, [sp, #0x428]
    cmp     r1, #0xa8
    movlo   r1, #0
    ldrbhs  r1, [sp, #0x4c9]
    cmp     r1, #0
    orrne   r0, r0, #0x02
    strb    r0, [r4, #0xa6]
    ldr     pc, =FW_A_000B05EC
.size skip_shuffle_mhit_hook, .-skip_shuffle_mhit_hook
#endif
.ltorg
