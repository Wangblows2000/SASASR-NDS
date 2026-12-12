#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
void func_020947f8(u32, u32, u32, u32);
void func_02098f00(u32, u32, u32);
void func_020996cc(u32);
void func_020996f4(u32);
u32 func_020b300c(u32, u32, u32, u32, u32, u32, u32, void *, u32);
void func_02097f80(void);
BOOL func_02097da8(s32);
void func_02094480(u32);
BOOL func_02097d54(void);
s32 func_02092758(u32);
void func_020b0b84(u32);
s32 func_0209492c(u32);
u32 func_02098ed8(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))

void func_02092b6c(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    func_020947f8(2, a1, a2, a3);
    F32(0x778) = s0;
    F32(0x77c) = s1;
    F32(0x7b0) = a0;
    func_02098f00(s2, s3, s4);
    func_020996cc(0x16);
    func_02094480(6);
    if (func_02097d54()) {
        return;
    }
    func_020996f4(2);
    F32(0x7c4) = 1;
    if (F32(0x10) == 0) {
        if (func_02092758(F32(0x678)) != 0) {
            return;
        }
    }
    F32(0x790) = func_02098ed8();
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = func_020b300c(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, func_02097f80, 0);
    }
    func_020b0b84(F32(0x10));
    if (func_02097da8(func_0209492c(F32(0x678)))) {
        return;
    }
}

#pragma thumb reset
