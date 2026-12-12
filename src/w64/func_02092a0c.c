#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
void func_020947f8(u32, u32, u32, u32);
void func_02098f00(u32, u32, u32);
void func_020d5208(void *, void *, u32);
void func_02093f80(s32, s32);
void func_020996cc(u32);
u32 func_020b300c(u32, u32, u32, u32, u32, u32, u32, void *, u32);
void func_02097f80(void);
BOOL func_02097da8(s32);
void func_02094480(u32);
BOOL func_02097d54(void);
s32 func_02092758(u32);
void func_020b0b84(u32);
s32 func_0209492c(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))

void func_02092a0c(u32 a0, void *a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5,
                   u32 s6, u32 s7, u32 s8) {
    func_020947f8(1, a3, s0, s1);
    F32(0x780) = s4;
    F32(0x624) = 1;
    F32(0x784) = s5;
    F32(0x778) = s2;
    F32(0x77c) = s3;
    F32(0x7b0) = a0;
    func_02098f00(s6, s7, s8);
    func_020d5208(a1, func_020996c0() + 0x694, a2);
    F32(0x6d4) = a2;
    if (a2 == 0) {
        func_02093f80(10, 0);
        return;
    }
    func_020996cc(0x16);
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = func_020b300c(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, func_02097f80, 0);
    }
    if (F32(0x5e0) == 0 && func_02097da8(5)) {
        return;
    }
    func_02094480(4);
    if (func_02097d54()) {
        return;
    }
    *(u8 *)(func_020996c0() + 0x14) = 3;
    if (F32(0x10) == 0) {
        if (func_02092758(F32(0x678)) != 0) {
            return;
        }
    } else {
        func_020b0b84(F32(0x10));
    }
    if (func_02097da8(func_0209492c(F32(0x678)))) {
        return;
    }
}

#pragma thumb reset
