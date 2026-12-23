/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void CTRDGi_ChangeLatestAccessCycle(u8 *p0) {
    *(u32 *)p0 = ((s32)(*(volatile u16 *)0x4000204 & 0xc) >> 2);
    *(u32 *)((u8 *)p0 + 0x4) = ((s32)(0x10 & *(volatile u16 *)0x4000204) >> 4);
    *(volatile u16 *)0x4000204 = ((*(volatile u16 *)0x4000204 & ~0xc) | 0xc);
    *(volatile u16 *)0x4000204 = (*(volatile u16 *)0x4000204 & ~0x10);
}

#pragma thumb reset
