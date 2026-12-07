/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020cea18(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p0 != 0) {
        *(volatile u16 *)0x400035c = p3;
        *(volatile u16 *)0x4000060 = ((0x80 | (((s32)p2 << 8) | ((s32)p1 << 6))) | (-16193 & *(volatile u16 *)0x4000060));
        return;
    }
    *(volatile u16 *)0x4000060 = (0xcf7f & *(volatile u16 *)0x4000060);
}

#pragma thumb reset
