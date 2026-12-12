#include <nitro/types.h>

#pragma thumb on

void func_020996ac(void);
u8 *func_020996c0(void);
void func_020996cc(u32);
void func_020d5174(void *, s32, u32);
void func_02099760(void);
void func_02099ac8(void);
void func_02097bd4(void);
void func_02094580(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_020925f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    u8 *p;
    func_020996ac();
    F32(0) = a1;
    F32(4) = a2;
    F32(8) = a3;
    F32(0x10) = 0;
    F32(0x5d8) = 0;
    F16(0x5d4) = 0;
    F32(0x5e0) = 0;
    func_020996cc(0);
    F8(0x19) = 0;
    F32(0x678) = 0;
    F32(0x684) = s0;
    F32(0x688) = s1;
    F32(0x68c) = s2;
    F32(0x690) = s3;
    func_020d5174(func_020996c0() + 0x694, 0, 0x40);
    F32(0x6d4) = 0;
    F32(0x770) = 0;
    F32(0x774) = 0;
    F32(0x780) = 0;
    F32(0x784) = 0;
    F32(0x788) = 0;
    F32(0x78c) = 0;
    F32(0x790) = 0;
    F8(0x794) = 0;
    F32(0x798) = 0;
    F8(0x15) = 0;
    F8(0x16) = 0;
    p = func_020996c0();
    *(u32 *)(p + 0x5f0) = 0;
    *(u32 *)(p + 0x5f4) = 0;
    F32(0x7c8) = 0;
    F32(0x7d4) = 1;
    F8(0x7b5) = 0;
    F8(0x7b6) = 0;
    F32(0x7b0) = 0;
    func_02099760();
    func_02099ac8();
    func_02097bd4();
    func_02094580(0);
}

#pragma thumb reset
