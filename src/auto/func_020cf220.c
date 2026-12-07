/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cedbc();
extern u8 data_02113a80[];
s32 func_020d4a9c();
s32 func_020d5088();

void func_020cf220(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020cedbc();
    s32 t1 = *(u32 *)data_02113a80;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            func_020d4a9c(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    func_020d5088(p0, (t0 + (s32)p1), p2);
}

#pragma thumb reset
