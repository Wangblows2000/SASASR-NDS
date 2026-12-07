/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205996c();
s32 func_020c8384();
s32 func_020c78cc();

s32 func_0205a700(u8 *p0) {
    s32 t0 = func_0205996c();
    if (t0 != 0) {
        return 1;
    }
    func_020c8384(((u8 *)p0 + 0x820c));
    func_020c78cc(*(u32 *)((u8 *)p0 + 0x8168));
    *(u32 *)((u8 *)p0 + 0x8168) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    return 0;
}

#pragma thumb reset
