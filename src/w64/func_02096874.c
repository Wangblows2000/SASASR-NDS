#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
s32 func_02099778(void);
void func_020972ac(void);
void func_02093f80(s32, s32);
s32 func_02099bbc(void);
void func_020b0118(u32);
BOOL func_02099df4(void);
BOOL func_02099adc(void);
BOOL func_02091aa0(u32, u32);
void func_02097214(void);
void func_020996cc(u32);
s32 func_02096634(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

s32 func_02096874(void) {
    s32 ret = 1;
    if (F32(0x798) != 0 || F8(0x15) == 3) {
        if (func_02099778() > 1) {
            func_020972ac();
        }
        if (F32(0x798) != 0) {
            func_02093f80(0x15, -80432);
        } else {
            func_02093f80(0x15, -80430);
        }
        return 0;
    }
    if (func_02099bbc() == 1) {
        return ret;
    }
    if (F32(0x57c) != 0) {
        F32(0x57c) = 0;
    }
    if (F32(0x618) != 0) {
        func_020b0118(F32(0x618));
        F32(0x618) = 0;
    }
    if ((func_02099df4() && F8(0x62f) != 0) || (func_02099adc() && func_02091aa0(F32(0x554), 1)) ||
        func_02099778() > 1) {
        func_02097214();
    } else {
        func_020996cc(3);
        ret = func_02096634(0);
    }
    return ret;
}

#pragma thumb reset
