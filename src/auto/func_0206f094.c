/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();

void func_0206f094(void) {
    s32 t0 = func_0206f1cc(0x10);
    *(u8 *)((u8 *)t0 + 0xd0c) = (*(u8 *)((u8 *)t0 + 0xd0c) & ~0x80);
}

#pragma thumb reset
