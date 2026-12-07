/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];

void func_0208ad94(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02120380 + 0x4);
    if ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x40) - 0x9) > (u32)1) {
        *(u32 *)((u8 *)t0 + 0x54) = p0;
    }
}

#pragma thumb reset
