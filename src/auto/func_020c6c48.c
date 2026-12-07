/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c78cc();
extern u8 data_02126808[];
s32 func_020c02b4();

void func_020c6c48(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        func_020c78cc(t0);
        s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x8) = 0;
            return;
        }
        func_020c02b4((((s32)data_02126808 + (*(u32 *)((u8 *)p0 + 0x10) * 0x24)) + 0xc), p0, data_02126808);
    }
}

#pragma thumb reset
