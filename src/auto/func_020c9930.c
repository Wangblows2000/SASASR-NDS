/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02128940[];
extern u8 data_02128e40[];
s32 func_020d6da8();

void func_020c9930(s32 p0, s32 p1, s32 p2) {
    if ((s32)p0 == 0xb) {
        if ((s32)p2 != 0) {
            s32 t0 = (*(u32 *)((u8 *)data_02128940 + 0x4) & ~0x20);
            *(u32 *)((u8 *)data_02128940 + 0x4) = t0;
            func_020d6da8(*(u32 *)((u8 *)data_02128e40 + 0x1c), data_02128940, t0);
        }
    }
}

#pragma thumb reset
