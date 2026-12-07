// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129540[];
void func_020d06d8();
void func_020d0f70();
extern u8 data_02113c48[];

s32 func_020d076c(s32 p0) {
    s32 t0 = *(u32 *)data_02129540;
    *(u32 *)data_02129540 = p0;
    s32 v1 = (s32)data_02129540;
    if ((s32)p0 != 0) {
        v1 = (s32)(u32)func_020d06d8;
    } else {
        v1 = (s32)(u32)func_020d0f70;
    }
    *(u32 *)data_02113c48 = v1;
    return t0;
}

#pragma thumb reset
