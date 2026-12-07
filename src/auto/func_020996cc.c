/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021205fc[];
s32 func_02099ec0();

void func_020996cc(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_021205fc + 0x4) + 0x61c);
    if (t0 != (s32)p0) {
        func_02099ec0(t0, p0);
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_021205fc + 0x4) + 0x61c) = p0;
}

#pragma thumb reset
