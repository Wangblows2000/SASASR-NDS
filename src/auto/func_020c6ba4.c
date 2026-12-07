/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021263b0[];
s32 func_020c02f0();
extern u8 data_021263bc[];
s32 func_020c6b74();
s32 func_020c02b4();
s32 func_020c6b38();

s32 func_020c6ba4(s32 p0) {
    s32 t0 = func_020c02f0(data_021263b0, 0);
    s32 v1 = t0;
    if (t0 == 0) {
        s32 t2 = func_020c02f0(data_021263bc, 0);
        s32 t3 = *(u8 *)(t2 + 0x3d);
        if ((s32)p0 < t3) {
            return 0;
        }
        func_020c6b74(t2, t3);
        v1 = t2;
    }
    func_020c02b4(data_021263b0, v1);
    *(u8 *)(v1 + 0x3d) = p0;
    func_020c6b38(v1);
    return v1;
}

#pragma thumb reset
