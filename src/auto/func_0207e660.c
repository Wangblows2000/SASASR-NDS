/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120280[];
s32 func_0207e920();

void func_0207e660(s32 p0) {
    if ((s32)p0 != *(s8 *)((u8 *)*(u32 *)data_02120280 + 0x62)) {
        func_0207e920(p0, 1);
        func_0207e920(*(s8 *)((u8 *)*(u32 *)data_02120280 + 0x62), 0);
        *(u8 *)(*(u32 *)data_02120280 + 0x62) = p0;
    }
}

#pragma thumb reset
