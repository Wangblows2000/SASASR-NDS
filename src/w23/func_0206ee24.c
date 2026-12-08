#include <nitro/types.h>

#pragma thumb on

u32 func_0206f250(void);
s32 func_0206f3d0(void);
s32 func_0206f3d4(void);
s32 func_02070d1c(void);
void func_0206f268(s32 st);
s32 func_0206f944(void);
u32 func_020d83fc(void);
void func_020d8410(u32 x);
u32 func_02070168(void);
void func_0206f208(s32 st);
s32 func_0206e8c4(void);
s32 func_020700d4(void);
s32 func_02070d74(void);
s32 func_0206f348(void);
void func_0206f324(void);

s32 func_0206ee24(void) {
    u32 st = func_0206f250();
    if (st == 1) {
        if (func_0206f3d0() != 0) {
            if (func_0206f3d4() != 0) {
                st = func_02070d1c();
            } else {
                func_0206f268(8);
                st = func_0206f944();
            }
        } else {
            func_0206f268(7);
            st = func_0206f944();
        }
    } else if (st < 7) {
        u32 irq = func_020d83fc();
        st = func_02070168();
        func_0206f208(st);
        func_020d8410(irq);
    } else if (st < 9) {
        st = func_0206e8c4();
    } else if (st < 10) {
        st = func_020700d4();
    } else if (st < 0x10) {
        st = func_02070d74();
    } else if (st == 0x11) {
        st = func_0206f944();
    }
    func_0206f208(st);
    if (st == 0x10) {
        s32 r = func_0206f348();
        func_0206f324();
        return r;
    }
    if (st == 0x12) {
        func_0206f324();
        return -1;
    }
    return 0;
}

#pragma thumb reset
