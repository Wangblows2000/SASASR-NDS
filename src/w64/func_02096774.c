#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
BOOL func_02099adc(void);
void func_02099ac8(void);
void func_020b0118(u32);
s32 func_02099718(void);
void func_020996cc(u32);
void func_02097260(u32);
s32 func_02099778(void);
u32 *func_020999a4(s32);
BOOL func_0209782c(u32, u32);
void func_02097090(u32);
s32 func_02099bbc(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_02096774(u32 a0, u32 a1) {
    s32 i;
    if (func_02099adc()) {
        func_02099ac8();
    }
    F8(0x6d8) = 0xff;
    if (F32(0x618) != 0) {
        func_020b0118(F32(0x618));
        F32(0x618) = 0;
    }
    F32(0x67c) = 0;
    if (func_02099718() == 2) {
        F8(0x18) = 0;
        F32(0x5dc) = 0;
        func_020996cc(0x11);
        F32(0x654) = 0;
        *(u16 *)(func_020996c0() + 0x632) = 0;
        func_02097260(a0);
        for (i = 1; i < func_02099778(); i++) {
            if (!func_0209782c(*func_020999a4(i), 0xd)) {
                return FALSE;
            }
        }
        if (func_02099778() == 1) {
            func_02097090(a1);
        }
    } else {
        func_02099bbc();
    }
    return TRUE;
}

#pragma thumb reset
