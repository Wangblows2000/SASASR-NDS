#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
s32 func_02099718(void);
BOOL func_02099a9c(s32);
void func_02099d50(void);
u64 func_020d7dd8(void);
s32 *func_02099978(void);
s32 func_02095f2c(s32, u32, u16, u32, u32, u32, u32, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))

s32 func_02095e3c(s32 a0, u32 a1, u16 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    s32 ret;
    *(u8 *)(func_020996c0() + 0x7b4) = 1;
    switch (func_02099718()) {
    case 1:
        if (func_02099a9c(a0)) {
            if (F32(0x5a4) == 0) {
            if (F32(0x61c) == 1) {
                if (F32(0x57c) == 0) {
                    u64 v;
                    u8 *p;
                    F32(0x5a4) = 1;
                    func_02099d50();
                    ret = 2;
                    v = func_020d7dd8();
                    p = func_020996c0();
                    *(u32 *)(p + 0x768) = (u32)v;
                    *(u32 *)(p + 0x76c) = (u32)(v >> 32);
                } else {
                    ret = 4;
                }
            } else {
                ret = 4;
            }
        } else if (F32(0x61c) == 3) {
            s32 *e = func_02099978();
            if (a0 == F32(0x554)) {
                if (*e < a0) {
                    u64 v;
                    u8 *p;
                    ret = 2;
                    v = func_020d7dd8();
                    p = func_020996c0();
                    *(u32 *)(p + 0x768) = (u32)v;
                    *(u32 *)(p + 0x76c) = (u32)(v >> 32);
                } else {
                    ret = 0xff;
                }
            } else {
                ret = 4;
            }
        } else {
            ret = 4;
        }
        } else {
            ret = 3;
            *(u8 *)(func_020996c0() + 0x7b4) = 0x14;
        }
        break;
    case 0:
    case 2:
        ret = func_02095f2c(a0, a1, a2, a3, s0, s1, s2, s3);
        break;
    }
    return ret;
}

#pragma thumb reset
