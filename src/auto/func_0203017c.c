/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_0200eea4();
extern u8 data_02103e80[];

s32 func_0203017c(void) {
    s32 t0 = func_02038328(0x14c);
    if (t0 != 0) {
        func_0200eea4();
        *(u32 *)t0 = (u32)data_02103e80;
        *(u32 *)((u8 *)t0 + 0x6c) = 0;
        *(u32 *)((u8 *)t0 + 0x70) = 0;
        *(u8 *)(t0 + 0x74) = 0;
        *(u32 *)(t0 + 0xc4) = 0;
    }
    return t0;
}

#pragma thumb reset
