/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
s32 func_02070fa0();
extern u8 data_02121bd0[];
s32 func_020b8d18();
s32 func_0206f268();

s32 func_02070e10(s32 p0) {
    s32 t0 = func_0206f1cc(1);
    s32 t1 = func_0206f1cc(4);
    func_02070fa0(t0, p0, t1);
    *(u32 *)data_02121bd0 = 4;
    s32 t2 = func_020b8d18(t1);
    if (t2 != 0) {
        func_0206f268(2);
        return 0x11;
    }
    return 0xc;
}

#pragma thumb reset
