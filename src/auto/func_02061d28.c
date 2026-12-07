/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210a820[];
s32 func_02038350();
s32 func_020632a8();
s32 func_02038344();

s32 func_02061d28(u8 *p0) {
    *(u32 *)p0 = (u32)data_0210a820;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x120);
    if (t0 != 0) {
        func_02038350(t0);
        *(u32 *)((u8 *)p0 + 0x120) = 0;
    }
    func_020632a8(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
