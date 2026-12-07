/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038344();

s32 func_02058f40(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
    func_02038344(p0, 0);
    return (s32)p0;
}

#pragma thumb reset
