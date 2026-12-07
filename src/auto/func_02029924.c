/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0070[];
s32 func_020339e8();

void func_02029924(s32 p0) {
    s32 t0 = func_020339e8(*(u32 *)data_027e0070, ((u8 *)p0 + 0x4));
    *(u32 *)((u8 *)p0 + 0xb50) = t0;
}

#pragma thumb reset
