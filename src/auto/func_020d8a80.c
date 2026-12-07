/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d8e90();
s32 func_020d8a38();
extern u8 data_02129b20[];
s32 func_020d8e9c();

s32 func_020d8a80(s32 p0) {
    s32 t0 = func_020d8a38(p0, (u32)func_020d8e90, 0);
    *(u32 *)((u8 *)data_02129b20 + 0x24) = t0;
    if (t0 == 0) {
        func_020d8e9c(t0, data_02129b20);
    }
    return *(u32 *)((u8 *)data_02129b20 + 0x24);
}

#pragma thumb reset
