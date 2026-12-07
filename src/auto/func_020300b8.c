/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_0200eea4();
extern u8 data_02104ac4[];
s32 func_0200d278();

s32 func_020300b8(void) {
    s32 t0 = func_02038328(0xe0);
    if (t0 != 0) {
        func_0200eea4();
        *(u32 *)t0 = (u32)data_02104ac4;
        *(u32 *)((u8 *)t0 + 0x5c) = 0;
        *(u32 *)((u8 *)t0 + 0x60) = 0x1000;
        *(u32 *)((u8 *)t0 + 0x64) = 0;
        *(u8 *)(t0 + 0x68) = 1;
        func_0200d278((t0 + 0x70), 1);
    }
    return t0;
}

#pragma thumb reset
