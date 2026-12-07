/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c1c();

void func_02063070(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x3c);
    if (t0 != 0) {
        s32 t1 = func_02063c1c(data_02118bec, t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x64) = t1;
    }
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x4);
    if (t2 != 0) {
        s32 t3 = func_02063c1c(data_02118bec, t2);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0xc) = t3;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0xc);
    }
}

#pragma thumb reset
