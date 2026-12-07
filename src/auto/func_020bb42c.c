// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
extern u8 data_02121dd8[];
s32 func_020bb360();

void func_020bb42c(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 v1 = (s32)p2;
        if ((s32)p2 == 0x7f000001) {
            v1 = *(u32 *)((u8 *)data_02121dd8 + 0x50);
        }
        *(u16 *)((u8 *)t0 + 0x1a) = p1;
        s32 t2 = *(u16 *)((u8 *)t0 + 0x1a);
        *(u16 *)((u8 *)t0 + 0x18) = t2;
        *(u32 *)((u8 *)t0 + 0x20) = v1;
        *(u32 *)((u8 *)t0 + 0x1c) = v1;
        if ((s32)p0 == 0) {
            s32 t3 = func_020bb360(p0, t2, v1);
            *(u16 *)((u8 *)t0 + 0xa) = t3;
            return;
        }
        *(u16 *)((u8 *)t0 + 0xa) = p0;
    }
}

#pragma thumb reset
