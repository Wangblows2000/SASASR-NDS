/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021056f0[];
extern u8 data_0210531c[];

void func_020218c4(u8 *p0) {
    *(u32 *)p0 = (u32)data_021056f0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x208) = 0;
    *(u8 *)((u8 *)p0 + 0x210) = 0;
    *(u32 *)((u8 *)p0 + 0x20c) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
    *(u8 *)((u8 *)p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)data_0210531c;
}

#pragma thumb reset
