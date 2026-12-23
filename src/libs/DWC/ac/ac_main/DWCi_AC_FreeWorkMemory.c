/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMemory_ac_main[];
s32 DWCi_AC_FreeMemory();

void DWCi_AC_FreeWorkMemory(void) {
    DWCi_AC_FreeMemory(8, *(u32 *)((u8 *)sMemory_ac_main + 0x8), 0xc);
    DWCi_AC_FreeMemory(0x10, *(u32 *)((u8 *)sMemory_ac_main + 0x10), 0xd28);
}

#pragma thumb reset
