/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209efe4();
extern u8 data_02121020[];
s32 func_0209f75c();
extern u8 data_0212100c[];
s32 func_0209c69c();
s32 func_0209efe8();
s32 func_0209efe0();

void func_020a0d8c(void) {
    func_0209efe4();
    s32 t0 = (*(u32 *)data_02121020 - 0x1);
    *(u32 *)data_02121020 = t0;
    if (t0 == 0) {
        func_0209f75c(data_02121020, t0);
        s32 t1 = *(u32 *)data_0212100c;
        s32 v2 = t1;
        if (t1 != 0) {
            func_0209c69c(v2);
            *(u32 *)data_0212100c = 0;
            v2 = 0;
        }
        func_0209efe8(v2);
        func_0209efe0();
        return;
    }
    func_0209efe8();
}

#pragma thumb reset
