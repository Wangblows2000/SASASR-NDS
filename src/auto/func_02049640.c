/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c5f24();
s32 func_020ce1a4();
extern u8 data_027e0098[];
s32 func_02039220();

void func_02049640(s32 p0) {
    func_020c5f24();
    s32 t0 = func_020ce1a4(0x14000, 0x47);
    s32 t1 = *(u32 *)data_027e0098;
    *(u32 *)((u8 *)t1 + 0x8) = t0;
    func_02039220(t1, t1);
    *(u32 *)((u8 *)p0 + 0xbc) = 0;
}

#pragma thumb reset
