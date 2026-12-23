/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMemory_ac_main[];

s32 DWCi_AC_GetMemory(s32 p0) {
    if ((1 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0xc);
    }
    if ((2 & (s32)p0) != 0) {
        return *(u32 *)sMemory_ac_main;
    }
    if ((4 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0x4);
    }
    if ((8 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0x8);
    }
    if (((s32)p0 & 0x10) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0x10);
    }
    return 0;
}

#pragma thumb reset
