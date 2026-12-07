/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210e9e4[];
s32 func_020758ec();
s32 func_02075984();
s32 func_0208ebf8();

void func_0208ea18(void) {
    if (*(u32 *)((u8 *)data_0210e9e4 + 0x4) != 0) {
        s32 t0 = *(u32 *)((u8 *)data_0210e9e4 + 0x54);
        if (t0 != 0) {
            func_020758ec(8, t0, 0);
            *(u32 *)((u8 *)data_0210e9e4 + 0x54) = 0;
        }
        s32 t1 = *(u32 *)((u8 *)data_0210e9e4 + 0x60);
        s32 v2 = t1;
        if (t1 != 0) {
            func_02075984(v2);
            *(u32 *)((u8 *)data_0210e9e4 + 0x64) = 0;
            *(u32 *)((u8 *)data_0210e9e4 + 0x60) = 0;
            v2 = 0;
        }
        func_0208ebf8(v2);
        *(u32 *)data_0210e9e4 = 2;
        *(u32 *)((u8 *)data_0210e9e4 + 0x4) = 0;
    }
}

#pragma thumb reset
