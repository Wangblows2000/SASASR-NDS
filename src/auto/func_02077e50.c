// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d712c();
extern u8 data_0211eb60[];

void func_02077e50(s32 p0) {
    func_020d712c(data_0211eb60, p0, 0);
}

#pragma thumb reset
