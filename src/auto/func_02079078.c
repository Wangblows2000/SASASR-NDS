// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211ed84[];
s32 func_020d72bc();
extern u8 data_0211ecf0[];
s32 func_020d72f8();

void func_02079078(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        if ((s32)p2 > 0) {
            func_020d72bc(data_0211ed84);
            ((s32 (*)())*(u32 *)((u8 *)data_0211ecf0 + 0xc))(p1);
            func_020d72f8(data_0211ed84);
        }
    }
}

#pragma thumb reset
