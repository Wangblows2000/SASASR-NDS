// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd74[];
s32 func_02075b54();

void func_02076684(void) {
    s32 t0 = *(u32 *)((u8 *)data_0211dd74 + 0xc);
    s32 v1;
    if (t0 != 0) {
        func_02075b54(t0);
        *(u32 *)((u8 *)data_0211dd74 + 0xc) = 0;
        v1 = 0;
    }
    s32 t2 = *(u32 *)((u8 *)data_0211dd74 + 0x4);
    if (t2 != 0) {
        func_02075b54(t2, v1);
        *(u32 *)((u8 *)data_0211dd74 + 0x4) = 0;
    }
}

#pragma thumb reset
