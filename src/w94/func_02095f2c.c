#include <nitro/types.h>

#pragma thumb on

typedef BOOL (*UnkFn_02095f2c)(u32, u32);

u8 *func_020996c0(void);
BOOL func_02099cf4(void);
BOOL func_020a35f0(u32, u32);
s32 func_0208fd44(u32);
BOOL func_02097c0c(u32);
s32 func_02099088(void);
BOOL func_02092588(void);
BOOL func_020999c4(u32);
s32 func_02099718(void);
void func_02098f54(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

s32 func_02095f2c(u32 a0, u32 a1, u32 a2, s32 a3, s32 a4, u32 a5, u32 a6, s32 a7) {
    s32 ret;
    if (func_02099cf4()) {
        F8(0x7b4) = 0x13;
        return 3;
    }
    if (a7 != 0) {
        F8(0x7b4) = 0x18;
        return 3;
    }
    if (a4 == 0) {
        if ((a3 == 0 && F8(0x15) != 0) || (a3 == 1 && F8(0x15) != 1) || (a3 == 3 && F8(0x15) != 2)) {
            F8(0x7b4) = 0x12;
            return 3;
        }
        if (F8(0x15) == 1) {
            if (!func_020a35f0(*(u32 *)func_020996c0(), a0) || func_0208fd44(a0) == -1) {
                return 0xff;
            }
            if (!func_02097c0c(a0)) {
                F8(0x7b4) = 0x15;
                return 3;
            }
        } else if (F8(0x15) == 2) {
            if (!func_020a35f0(*(u32 *)func_020996c0(), a0) || func_0208fd44(a0) == -1) {
                return 0xff;
            }
        }
    }
    {
        u8 *w = func_020996c0();
        if (w[0x17] + 1 == func_02099088()) {
            ret = 3;
            F8(0x7b4) = 0x10;
        } else if (F32(0x61c) == 0x16) {
            ret = 4;
        } else if (func_02092588() || F32(0x48) != 0) {
            ret = 3;
            F8(0x7b4) = 0x11;
        } else if (a5 != F32(0x7b0)) {
            ret = 3;
            F8(0x7b4) = 0x12;
        } else if (func_020999c4(a0)) {
            ret = 0xff;
        } else if (!((F32(0x61c) == 0xd || F32(0x61c) == 2 || F32(0x61c) == 3) &&
                     (F32(0x5d8) != 0 || F16(0x5d4) != 0) && (a1 != 0 || a2 != 0))) {
            if (F32(0x61c) == 0xe && a0 == F32(0x5dc)) {
                ret = 0xff;
            } else {
                ret = 4;
            }
        } else {
            if (F8(0x14) != 2 && F32(0x67c) != 0) {
                if (a0 == F32(0x67c)) {
                    if ((s32)F32(0x678) < (s32)a0) {
                        ret = 2;
                    } else {
                        ret = 0xff;
                    }
                    goto done;
                } else {
                    ret = 3;
                    F8(0x7b4) = 0x17;
                    goto done;
                }
            }
            ret = 2;
        }
    }
done:
    if (ret == 2) {
        if (F32(0x7b8) != 0) {
            if (!((UnkFn_02095f2c)F32(0x7b8))(a6, F32(0x7c0))) {
                F8(0x7b4) = 0x16;
                return 3;
            }
        }
        if (func_02099718() == 0) {
            func_02098f54(1);
        }
    }
    return ret;
}

#pragma thumb reset
