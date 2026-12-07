/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200c44c();
extern u8 data_021145fc[];

void func_02022764(s32 p0) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x218) - 0x1);
    *(u32 *)((u8 *)p0 + 0x218) = t0;
    func_0200c44c(*(u32 *)data_021145fc, 5, t0);
}

#pragma thumb reset
