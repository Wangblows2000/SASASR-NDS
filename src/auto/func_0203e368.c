/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211546c[];
s32 func_0203e414();

void func_0203e368(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)p0 = 0;
    func_0203e414(data_0211546c, p0);
}

#pragma thumb reset
