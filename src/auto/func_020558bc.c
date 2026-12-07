/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02109058[];
s32 func_02053c04();
s32 func_02038344();

s32 func_020558bc(u8 *p0) {
    *(u32 *)p0 = (u32)data_02109058;
    func_02053c04(*(u32 *)((u8 *)p0 + 0x8));
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
