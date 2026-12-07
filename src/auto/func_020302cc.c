/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_0200eea4();
extern u8 data_02107d60[];

s32 func_020302cc(void) {
    s32 t0 = func_02038328(0x9c);
    if (t0 != 0) {
        func_0200eea4();
        *(u32 *)t0 = (u32)data_02107d60;
        *(u32 *)((u8 *)t0 + 0x50) = -1;
        *(u32 *)(t0 + 0x8c) = 0;
        *(u32 *)(t0 + 0x90) = 0;
    }
    return t0;
}

#pragma thumb reset
