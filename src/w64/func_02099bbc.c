#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 w[10];
} UnkEnt_02099bbc;

u8 *func_020996c0(void);
BOOL func_02099adc(void);
void func_020d5174(void *, s32, u32);
void func_020b0118(u32);
void func_02096720(u32);
BOOL func_02096258(void);
void func_02099ac8(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_02099bbc(void) {
    if (F32(0x5a4) == 0) {
        return FALSE;
    }
    F32(0x5a4) = 0;
    F32(0x5a8) = F32(0x61c);
    if (func_02099adc()) {
        *(UnkEnt_02099bbc *)(func_020996c0() + 0x5ac) = *(UnkEnt_02099bbc *)(func_020996c0() + 0x554);
    } else {
        func_020d5174(func_020996c0() + 0x5ac, 0, 0x28);
    }
    if (F32(0x618) != 0) {
        u8 *p;
        func_020b0118(F32(0x618));
        F32(0x618) = 0;
        F8(0x5f8) = 0;
        F32(0x5fc) = 0;
        p = func_020996c0();
        *(u64 *)(p + 0x600) = 0;
    }
    if (F32(0x61c) == 3 || F32(0x61c) == 5 || F32(0x61c) == 6 || F32(0x61c) == 0xe || F32(0x61c) == 0xf) {
        if (F32(0x67c) != 0) {
            func_02096720(0);
            if (func_02096258()) {
                func_02099ac8();
                return TRUE;
            }
        }
        F8(0x18) = 0;
        F32(0x5dc) = 0;
    }
    func_02099ac8();
    return TRUE;
}

#pragma thumb reset
