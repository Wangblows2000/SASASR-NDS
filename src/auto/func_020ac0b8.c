/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ac240();
s32 func_020ac228();
s32 func_020e378c();
s32 func_0209c67c();
s32 func_020e37a0();
s32 func_020e384c();
s32 func_020ac1e0();
s32 func_0209c69c();

s32 func_020ac0b8(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020ac240();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020ac228(t0);
    s32 t2 = func_020e378c();
    s32 t3 = func_020e378c(p2);
    s32 t4 = func_0209c67c(((t2 + t3) + 0x1));
    func_020e37a0(t4, t1);
    func_020e384c(t4, p2);
    func_020ac1e0(t0, t4);
    func_0209c69c(t4);
    s32 t5 = func_020ac228(t0);
    return t5;
}

#pragma thumb reset
