/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117600[];
s32 func_0203f61c();

void func_0203f570(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)p0 = 0;
    func_0203f61c(data_02117600, p0);
}

#pragma thumb reset
