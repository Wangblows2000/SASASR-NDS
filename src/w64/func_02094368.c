#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
s32 func_020918f8(void);
void func_02093f80(s32, s32);
void func_020b0118(u32);
s32 func_02099778(void);
void func_020ad70c(u32);
void func_020996cc(u32);
u64 func_020d7dd8(void);
void func_02097090(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_02094368(s32 a0, s32 a1) {
    if (func_020918f8() != 4) {
        return FALSE;
    }
    if (F8(0x14) == 2) {
        return TRUE;
    }
    if (a0 != 0) {
        func_02093f80(a0, a1 - 80000);
        return TRUE;
    }
    if (F8(0x62a) == 1 || F8(0x629) == 1) {
        return TRUE;
    }
    if (F32(0x618) != 0) {
        func_020b0118(F32(0x618));
        F32(0x618) = 0;
    }
    if (func_02099778() > 1) {
        if (F8(0x629) == 0) {
            F8(0x629) = 2;
            func_020ad70c(**(u32 **)(func_020996c0() + 4));
        }
    } else if (F8(0x15) == 3) {
        func_02093f80(0x15, -80430);
    } else if (F32(0x61c) == 1) {
        func_020996cc(0x15);
        u64 v = func_020d7dd8();
        u8 *p = func_020996c0();
        *(u32 *)(p + 0x668) = (u32)v;
        *(u32 *)(p + 0x66c) = (u32)(v >> 32);
    } else {
        func_02097090(1);
    }
    return TRUE;
}

#pragma thumb reset
