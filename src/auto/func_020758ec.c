/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02075894();
extern u8 data_0211dd50[];

void func_020758ec(s32 p0, s32 p1) {
    if ((s32)p1 != 0) {
        s32 t0 = func_02075894(p1);
        ((s32 (*)())*(u32 *)data_0211dd50)(p0, t0, (*(u32 *)((u8 *)t0 + 0x4) + 0x20));
    }
}

#pragma thumb reset
