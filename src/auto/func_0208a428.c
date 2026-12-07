/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120378[];
void func_0208a44c();
s32 func_0208e3c4();

void func_0208a428(s32 p0) {
    s32 t0 = *(u32 *)data_02120378;
    s32 t1 = (*(u8 *)((u8 *)*(u32 *)data_02120378 + 0x1d) + 0x1);
    *(u8 *)((u8 *)t0 + 0x1d) = t1;
    if ((u32)*(u8 *)((u8 *)*(u32 *)data_02120378 + 0x1d) >= (u32)8) {
        func_0208e3c4(p0, (u32)func_0208a44c, t1, t0);
    }
}

#pragma thumb reset
