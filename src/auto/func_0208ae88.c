/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];
void func_0208aec8();
s32 func_020decf0();
s32 func_0208ad94();

s32 func_0208ae88(void) {
    if ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x40) - 0x4) <= (u32)2) {
        return 1;
    }
    s32 t0 = func_020decf0((u32)func_0208aec8);
    if (t0 != 2) {
        func_0208ad94();
        return 0;
    }
    *(u16 *)(*(u32 *)((u8 *)data_02120380 + 0x4) + 0x50) = 0;
    *(u16 *)(*(u32 *)((u8 *)data_02120380 + 0x4) + 0x52) = 1;
    return 1;
}

#pragma thumb reset
