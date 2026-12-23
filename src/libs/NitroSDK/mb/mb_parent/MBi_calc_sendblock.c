#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

extern u32 sNextBlockFlags_mb_parent;

void MBi_calc_sendblock(u32 aid) {
    u8 *e;
    u16 cur;
    u16 ref;
    if (!(sNextBlockFlags_mb_parent & (1 << aid))) {
        return;
    }
    if (((u8 (*)[0x5d4])gMBParentWork)[aid][0x1d52] == 0) {
        return;
    }
    e = gMBParentWork + aid * 0x5d4;
    if (*(u16 *)(e + 0x1d4c) == 0) {
        return;
    }
    cur = *(u16 *)(e + 0x1d48);
    ref = *(u16 *)(e + 0x1d4a);
    if (ref <= cur && cur <= ref + 2) {
        *(u16 *)(e + 0x1d48) = *(volatile u16 *)(e + 0x1d48) + 1;
    } else {
        *(u16 *)(e + 0x1d48) = ref;
    }
}

#pragma thumb reset
