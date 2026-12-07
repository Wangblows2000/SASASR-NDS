/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209efe4();
extern u8 data_02121020[];
s32 func_0209efdc();
extern u8 data_0210f6d0[];
extern u8 data_0210f6cc[];
s32 func_0209efe8();

void func_020a0d54(void) {
    func_0209efe4();
    s32 t0 = (*(u32 *)data_02121020 + 0x1);
    *(u32 *)data_02121020 = t0;
    if (t0 == 1) {
        func_0209efdc(data_02121020, t0);
        *(u32 *)data_0210f6d0 = 0x7d;
        *(u32 *)data_0210f6cc = 0xfa;
        return;
    }
    func_0209efe8(data_02121020, t0);
}

#pragma thumb reset
