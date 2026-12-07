/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8cac();
extern u8 data_0210f0dc[];
extern u8 data_0210f0e8[];
extern u8 data_0210f0f8[];
s32 func_0209c578();
extern u8 data_0210f120[];

s32 func_0209bef8(s32 p0, s32 p1) {
    s32 t0 = func_020b8cac(p0, 3, 0);
    s32 v1;
    if ((s32)p1 != 0) {
        v1 = (t0 & ~4);
    } else {
        v1 = (t0 | 4);
    }
    s32 t2 = func_020b8cac(p0, 4, v1);
    if (t2 == 0) {
        s32 v3 = (s32)data_0210f0dc;
        if ((s32)p1 == 0) {
            v3 = (s32)data_0210f0e8;
        }
        func_0209c578(0xa, 0, 0x10, data_0210f0f8, p0, v3);
        return 1;
    }
    s32 v4 = (s32)data_0210f0dc;
    if ((s32)p1 == 0) {
        v4 = (s32)data_0210f0e8;
    }
    func_0209c578(0xa, 0, 0x10, data_0210f120, p0, v4);
    return 0;
}

#pragma thumb reset
