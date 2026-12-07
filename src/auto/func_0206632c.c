/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();

void func_0206632c(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x10);
    if (t0 != 0) {
        s32 t1 = func_02063c1c(data_02118bec, t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x24) = t1;
        *(u32 *)((u8 *)p0 + 0xe0) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x24);
    }
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0xc);
    if (t2 != 0) {
        s32 t3 = func_02063c1c(data_02118bec, t2);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x20) = t3;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x20);
    }
}

#pragma thumb reset
