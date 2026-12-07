/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02048bd0();

void func_020405c8(u8 *p0) {
    func_02048bd0();
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u8 *)((u8 *)p0 + 0x15) = 0;
    *(u8 *)((u8 *)p0 + 0x14) = 0;
}

#pragma thumb reset
