/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021078c4[];
extern u8 data_02118c0c[];
s32 func_02064a74();
extern u8 data_02118c80[];
s32 func_02065740();
extern u8 data_0210320c[];
extern u8 data_027e0188[];
s32 func_02039bd8();
s32 func_02038344();

s32 func_020366e4(u8 *p0) {
    *(u32 *)p0 = (u32)data_021078c4;
    if (*(u32 *)((u8 *)p0 + 0x10) != 0) {
        func_02064a74(data_02118c0c, 0xcf9c784e);
        func_02065740(data_02118c80, ((u8 *)p0 + 0x10));
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    *(u32 *)p0 = (u32)data_0210320c;
    func_02039bd8(*(u32 *)data_027e0188, p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
