#include <nitro/types.h>
#include <w29/slot364.h>

#pragma thumb on

void func_020d5174(void *dst, u8 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
u8 func_02074000(void *p);
void func_02089068(s32 i);

/* The slot is addressed by a byte offset; w->s[i] shares one hoisted address instead. */
#define SLOT_02088d10 ((UnkBody_w29_f0 *)(w + off))

void func_02088d10(void) {
    u8 *w = (u8 *)data_02120364;
    UnkSlot_w29_100 *cur = (UnkSlot_w29_100 *)(w + 4 * sizeof(UnkSlot_w29_100));
    u32 off = cur->u.c.idx * sizeof(UnkSlot_w29_100);

    *SLOT_02088d10 = cur->b;
    if (cur->u.c.f4f5) {
        func_020d5174(SLOT_02088d10->fc0, 0, 4);
        func_020d5174(SLOT_02088d10->fc4, 0, 4);
        SLOT_02088d10->fd0 = 0;
    } else {
        func_020d5208(cur->b.fc0, SLOT_02088d10->fc0, 4);
        func_020d5208(cur->b.fc4, SLOT_02088d10->fc4, 4);
        SLOT_02088d10->fd0 = func_02074000(cur->u.c.f4f0);
    }
    if (cur->u.c.f4f6) {
        func_020d5174(SLOT_02088d10->fc8, 0, 8);
    } else {
        func_020d5208(cur->b.fc8, SLOT_02088d10->fc8, 8);
    }
    func_02089068(cur->u.c.idx);
}

#pragma thumb reset
