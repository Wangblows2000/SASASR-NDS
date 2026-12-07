/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c9958();
extern u8 data_02128e80[];

void func_020c9df0(u8 *p0) {
    func_020c9958(p0, 2, 1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x10) = (u32)data_02128e80;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x14) = 1;
    func_020c9958(p0, 6, 1);
}

#pragma thumb reset
