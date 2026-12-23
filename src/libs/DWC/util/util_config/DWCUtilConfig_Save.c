#include <nitro/types.h>
#include <w29/slot364.h>

#pragma thumb on

void MI_CpuFill8(void *dst, u8 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u8 DWCi_BACKUPlConvMaskCidr(void *p);
void DWCUtilConfig_WriteSlot(s32 i);

/* The slot is addressed by a byte offset; w->s[i] shares one hoisted address instead. */
#define SLOT_02088d10 ((UnkBody_w29_f0 *)(w + off))

void DWCUtilConfig_Save(void) {
    u8 *w = (u8 *)sWork_util_config;
    UnkSlot_w29_100 *cur = (UnkSlot_w29_100 *)(w + 4 * sizeof(UnkSlot_w29_100));
    u32 off = cur->u.c.idx * sizeof(UnkSlot_w29_100);

    *SLOT_02088d10 = cur->b;
    if (cur->u.c.f4f5) {
        MI_CpuFill8(SLOT_02088d10->fc0, 0, 4);
        MI_CpuFill8(SLOT_02088d10->fc4, 0, 4);
        SLOT_02088d10->fd0 = 0;
    } else {
        MI_CpuCopy8(cur->b.fc0, SLOT_02088d10->fc0, 4);
        MI_CpuCopy8(cur->b.fc4, SLOT_02088d10->fc4, 4);
        SLOT_02088d10->fd0 = DWCi_BACKUPlConvMaskCidr(cur->u.c.f4f0);
    }
    if (cur->u.c.f4f6) {
        MI_CpuFill8(SLOT_02088d10->fc8, 0, 8);
    } else {
        MI_CpuCopy8(cur->b.fc8, SLOT_02088d10->fc8, 8);
    }
    DWCUtilConfig_WriteSlot(cur->u.c.idx);
}

#pragma thumb reset
