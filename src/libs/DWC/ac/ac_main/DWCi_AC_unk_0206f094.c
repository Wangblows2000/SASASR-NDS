/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();

void DWCi_AC_unk_0206f094(void) {
    s32 t0 = DWCi_AC_GetMemory(0x10);
    *(u8 *)((u8 *)t0 + 0xd0c) = (*(u8 *)((u8 *)t0 + 0xd0c) & ~0x80);
}

#pragma thumb reset
