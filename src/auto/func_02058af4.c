/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02059704();

s32 func_02058af4(u8 *p0) {
    func_02059704();
    if (*(u32 *)((u8 *)p0 + 0x7c) != 6) {
        return 5;
    }
    *(u32 *)((u8 *)p0 + 0x7c) = 4;
    return 0;
}

#pragma thumb reset
