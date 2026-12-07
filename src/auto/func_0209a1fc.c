/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02075744();
s32 func_020918c4();
s32 func_02091814();
s32 func_0209a884();
extern u8 data_02120d5c[];

s32 func_0209a1fc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_02075744();
    if (t0 != 0) {
        return 0;
    }
    s32 t1 = func_020918c4(p0);
    if (t1 == 0) {
        return 0;
    }
    if ((s32)p2 > 0x5b6) {
        return 0;
    }
    s32 t2 = func_02091814(0x5b6);
    func_0209a884(t2, p0, p1, p2, 1);
    s32 t3 = *(u32 *)data_02120d5c;
    s32 t4 = *(u32 *)((u8 *)*(u32 *)data_02120d5c + 0x700);
    if (t4 != 0) {
        ((s32 (*)())t4)(p2, p0, *(u32 *)((u8 *)t3 + 0x710), t4);
    }
    return 1;
}

#pragma thumb reset
