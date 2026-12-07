/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200ef1c();

s32 func_02017d78(s32 p0) {
    func_0200ef1c();
    *(u16 *)((u8 *)p0 + 0x50) = 0x7c1f;
    *(u16 *)((u8 *)p0 + 0x52) = 0x3def;
    return 1;
}

#pragma thumb reset
