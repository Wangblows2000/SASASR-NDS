/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114600[];
s32 func_0200ccac();
s32 func_0200cc90();

void func_0202c554(s32 p0, s32 p1) {
    func_0200ccac(*(u32 *)data_02114600, ((u8 *)p0 + 0x7e8));
    *(u32 *)((u8 *)p0 + 0x7ec) = p1;
    func_0200cc90(*(u32 *)data_02114600, ((u8 *)p0 + 0x7e8));
}

#pragma thumb reset
