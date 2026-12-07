/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02037fe0();
s32 func_02038338();
extern u8 data_02118a40[];
s32 func_0205e5a4();
s32 func_02037ff8();

void func_02053adc(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 1;
    func_02037fe0(2);
    s32 t0 = func_02038338(0x3800);
    *(u32 *)((u8 *)data_02118a40 + 0x8) = t0;
    *(u32 *)data_02118a40 = t0;
    func_0205e5a4(((u8 *)p0 + 0x8), t0, 0x3800);
    func_02037ff8();
}

#pragma thumb reset
