/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();

void func_020643d0(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x8);
    if (t0 != 0) {
        s32 t1 = func_02063c1c(data_02118bec, t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x18) = t1;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x18);
    }
}

#pragma thumb reset
