/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0204f394();
s32 func_020e378c();
s32 func_020e1294();
extern u8 data_02104fa0[];
s32 func_020d680c();

void func_0201f9d4(u8 *p0, u8 *p1) {
    if (*(u16 *)p1 != 0) {
        s32 t0 = func_0204f394(p1);
        s32 t1 = func_020e378c();
        s32 v2 = t1;
        if (t1 > 0xa) {
            v2 = 0xa;
        } else {
            if (v2 == 0) {
                *(u8 *)((u8 *)p0 + 0x11) = 0;
                return;
            }
        }
        func_020e1294(((u8 *)p0 + 0x11), t0, v2);
        *(u8 *)((u8 *)((s32)p0 + v2) + 0x11) = 0;
        return;
    }
    func_020d680c(((u8 *)p0 + 0x11), data_02104fa0);
}

#pragma thumb reset
