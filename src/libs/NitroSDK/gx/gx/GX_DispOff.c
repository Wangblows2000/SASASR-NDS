/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsDispOn[];
extern u8 sDispMode[];
s32 PMi_SetDispOffCount();

void GX_DispOff(void) {
    s32 t0 = *(volatile u32 *)0x4000000;
    *(u16 *)sIsDispOn = 0;
    *(u16 *)sDispMode = ((u32)(0x30000 & t0) >> 0x10);
    *(volatile u32 *)0x4000000 = (t0 & 0xfffcffff);
    PMi_SetDispOffCount((t0 & 0xfffcffff), 0x4000000, 0xfffcffff);
}

#pragma thumb reset
