/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205e478();

void func_0205f060(void) {
    s32 t0 = func_0205e478();
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x64))(t0, 0);
}

#pragma thumb reset
