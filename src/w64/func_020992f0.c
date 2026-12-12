#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
void func_020b322c(u32);
void func_020996cc(u32);
void func_02096444(u32, u32, u32);
BOOL func_02096258(void);
BOOL func_020a35f0(u32, u32);
void func_02096278(u32, u32);
s32 func_0209492c(u32);
BOOL func_02097da8(s32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_020992f0(void) {
    BOOL ret;
    if (F32(0x5e0) != 0) {
        func_020b322c(F32(0x5e0));
    }
    if (F32(0x798) != 0) {
        func_020996cc(0xc);
    } else if (F8(0x15) == 0) {
        func_020996cc(2);
    } else if (F8(0x15) == 1) {
        func_020996cc(3);
        func_02096444(0, 1, 0);
        if (func_02096258()) {
            ret = FALSE;
        } else {
            ret = TRUE;
        }
        return ret;
    } else if (F8(0x15) == 2) {
        func_020996cc(0xd);
        F8(0xd) = 1;
        return TRUE;
    } else if (F8(0x15) == 3) {
        if (func_020a35f0(F32(0), F32(0x554))) {
            func_020996cc(3);
            func_02096278(F32(0x554), 0);
            if (func_02096258()) {
                return FALSE;
            }
        }
        return TRUE;
    }
    F32(0x67c) = 0;
    ret = FALSE;
    if (!func_02097da8(func_0209492c(F32(0x67c)))) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
