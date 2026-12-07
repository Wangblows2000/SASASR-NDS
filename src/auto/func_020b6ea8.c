/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021136cc[];
extern u8 data_02121e28[];
extern u8 data_02121de8[];
extern u8 data_02121e04[];
extern u8 data_02121e48[];
extern u8 data_02121bd0[];

s32 func_020b6ea8(void) {
    s32 t0 = *(u32 *)data_021136cc;
    *(u32 *)data_02121e28 = *(u32 *)((u8 *)*(u32 *)data_021136cc + 0x4);
    *(u32 *)data_02121de8 = *(u32 *)((u8 *)t0 + 0x8);
    *(u32 *)data_02121e04 = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)data_02121e48 = *(u32 *)((u8 *)t0 + 0x10);
    *(u32 *)((u8 *)data_02121e48 + 0x4) = *(u32 *)((u8 *)t0 + 0x14);
    s32 t1 = (2 | *(u32 *)((u8 *)data_02121bd0 + 0x8));
    *(u32 *)((u8 *)data_02121bd0 + 0x8) = t1;
    return t1;
}

#pragma thumb reset
