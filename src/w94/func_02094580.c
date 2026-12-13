#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
u16 func_0208f65c(u32);
void func_020d5074(u32, void *, u32);
void func_020d5174(void *, u32, u32);
void func_02099d50(void);
s32 func_02099718(void);
void func_020996cc(u32);
void func_02099760(void);
void func_02099ac8(void);

#define F64(o) (*(u64 *)(func_020996c0() + (o)))
#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_02094580(s32 a0) {
    F8(0xc) = 0;
    F8(0x5f8) = 0;
    F16(0x5fa) = func_0208f65c(0x10000);
    F32(0x5fc) = 0;
    F64(0x600) = 0;
    F64(0x608) = 0;
    F8(0x620) = 0;
    F8(0x62a) = 0;
    F8(0x62b) = 0;
    F8(0x62c) = 0;
    F8(0x62d) = 0;
    F8(0x628) = 0;
    F8(0x629) = 0;
    F16(0x632) = 0;
    F64(0x658) = 0;
    F64(0x668) = 0;
    func_020d5074(0, func_020996c0() + 0x6d8, 0x98);
    F32(0x5a4) = 0;
    func_02099d50();
    if (a0 == 2) {
        if (func_02099718() == 2) {
            func_020996cc(0xd);
            return;
        }
        if (func_02099718() == 1) {
            func_020996cc(1);
            return;
        }
        return;
    }
    F8(0x18) = 0;
    F32(0x5dc) = 0;
    F32(0x5e4) = 0;
    F16(0x630) = 0;
    F8(0x621) = 0;
    F32(0x638) = 0;
    F64(0x63c) = 0;
    F32(0x644) = 0;
    F64(0x648) = 0;
    F32(0x650) = 0;
    F32(0x67c) = 0;
    func_020d5074(0, func_020996c0() + 0x610, 0xc);
    F32(0x788) = 0;
    F32(0x78c) = 0;
    F8(0x794) = 0;
    F8(0x7a8) = 1;
    F32(0x7ac) = 0;
    F8(0x16) = 0;
    F8(0xd) = 0;
    F32(0x7b8) = 0;
    F32(0x7c0) = 0;
    func_02099760();
    func_02099ac8();
    F32(0x57c) = 0;
    if (a0 == 1) {
        if (F8(0x15) == 0 || F8(0x15) == 1) {
            func_020996cc(0x16);
            return;
        }
        return;
    }
    F8(0x14) = 0;
    F8(0x17) = 0;
    *(char *)(func_020996c0() + 0x4c) = 0;
    F32(0x680) = 0;
    F8(0x62e) = 0;
    F64(0x670) = 0;
    F32(0x778) = 0;
    F32(0x77c) = 0;
    func_020d5174(func_020996c0() + 0x7bc, 0, 4);
}

#pragma thumb reset
