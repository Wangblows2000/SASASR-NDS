/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableIrqMask(s32 p0) {
    u16 t0 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 0;
    u32 t1 = *(volatile u32 *)0x4000210;
    *(volatile u32 *)0x4000210 = (~(s32)p0 & t1);
    u16 t2 = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = t0;
    return t1;
}

#pragma thumb reset
