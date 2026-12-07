/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210af18[];
s32 func_020e378c();
s32 func_02060de8();
extern u8 data_0211948c[];

s32 func_020672b0(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    s32 t0 = func_020e378c(data_0210af18);
    s32 t1 = func_02060de8(data_0210af18, t0, 0x4c11db7);
    *(u32 *)((u8 *)data_0211948c + 0x10) = t1;
    *(u32 *)((u8 *)data_0211948c + 0x14) = 0;
    *(u32 *)((u8 *)data_0211948c + 0x4) = 1;
    return (s32)p0;
}

#pragma thumb reset
