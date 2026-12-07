/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02067740();
s32 func_020676c0();
extern u8 data_021139a8[];
extern u8 data_021139a0[];

void func_02066e78(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14) + 0x14) != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x18);
        if (t1 != 0) {
            func_02067740(t1, 0x11c);
            func_020676c0(*(u32 *)((u8 *)t0 + 0x14));
            ((s32 (*)())*(u32 *)data_021139a8)(*(u32 *)((u8 *)t0 + 0x14));
            ((s32 (*)())*(u32 *)data_021139a0)(*(u32 *)((u8 *)t0 + 0x18));
        }
    }
    *(u32 *)((u8 *)t0 + 0x14) = 0;
    *(u32 *)((u8 *)t0 + 0x18) = 0;
}

#pragma thumb reset
