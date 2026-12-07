/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f28c();
s32 func_0206f2ec();

s32 func_02070f5c(s32 p0) {
    func_0206f28c(*(u8 *)((u8 *)p0 + 0xd0d));
    func_0206f2ec(*(u8 *)((u8 *)p0 + 0xd0d));
    return 0x10;
}

#pragma thumb reset
