/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020567e8();
extern u8 data_02109730[];

s32 func_02059018(u8 *p0, s32 p1) {
    func_020567e8();
    *(u32 *)p0 = (u32)data_02109730;
    *(u32 *)((u8 *)p0 + 0x73c) = p1;
    *(u8 *)((u8 *)p0 + 0x740) = 0;
    *(u32 *)((u8 *)p0 + 0x800) = 0;
    *(u32 *)((u8 *)p0 + 0x804) = 0;
    *(u32 *)((u8 *)p0 + 0x808) = 0;
    return (s32)p0;
}

#pragma thumb reset
