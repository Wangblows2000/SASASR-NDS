#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
void func_02096f88(void);
BOOL func_02091a54(void);
void func_020b0118(u32);
void func_020ad70c(u32);
void func_02096720(u32);
BOOL func_02096258(void);
void func_02097010(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_02096e30(void) {
    BOOL flag;
    F32(0x680) = 0;
    flag = FALSE;
    if (F32(0x61c) == 0x16) {
        func_02096f88();
        return;
    }
    if (func_02091a54()) {
        flag = TRUE;
    }
    F8(0x62a) = 1;
    if (F8(0x14) == 3) {
        if (F32(0x618) != 0) {
            func_020b0118(F32(0x618));
            F32(0x618) = 0;
        }
        F8(0x62a) = 1;
        if (flag) {
            func_020ad70c(**(u32 **)(func_020996c0() + 4));
        } else {
            func_02096720(0);
            if (func_02096258()) {
                return;
            }
        }
        func_02096f88();
        return;
    }
    if (F32(0x61c) == 3 || F32(0x61c) == 4 || F32(0x61c) == 5 || F32(0x61c) == 6 || F32(0x61c) == 0xe ||
        F32(0x61c) == 0xf) {
        if (F32(0x67c) != 0) {
            func_02096720(0);
            if (func_02096258()) {
                return;
            }
        }
        func_02097010();
        if (func_02096258()) {
            return;
        }
    }
    if (F32(0x618) != 0) {
        func_020b0118(F32(0x618));
        F32(0x618) = 0;
    }
    if (flag) {
        F8(0x62a) = 1;
        func_020ad70c(**(u32 **)(func_020996c0() + 4));
    }
    func_02096f88();
}

#pragma thumb reset
