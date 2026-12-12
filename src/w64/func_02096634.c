#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
u64 func_020d7dd8(void);
void func_02099ac8(void);
void func_020996cc(u32);
s32 func_0209492c(u32);
BOOL func_02097da8(s32);
void func_02096444(u32, u32, u32);
BOOL func_02096258(void);
void func_02093f80(s32, s32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_02096634(u32 a0) {
    u64 v;
    u8 *p;
    F32(0x67c) = 0;
    F8(0x628) = 0;
    v = func_020d7dd8();
    p = func_020996c0();
    *(u32 *)(p + 0x648) = (u32)v;
    *(u32 *)(p + 0x64c) = (u32)(v >> 32);
    func_02099ac8();
    if (F32(0x798) != 0) {
        func_020996cc(0xc);
        if (func_02097da8(func_0209492c(0))) {
            return FALSE;
        }
    } else if (F8(0x15) == 0) {
        func_020996cc(2);
        if (a0 != 0) {
            F32(0x5e4) = 1;
            v = func_020d7dd8();
            p = func_020996c0();
            *(u32 *)(p + 0x5e8) = (u32)v;
            *(u32 *)(p + 0x5ec) = (u32)(v >> 32);
        } else if (func_02097da8(func_0209492c(0))) {
            return FALSE;
        }
    } else if (F8(0x15) == 1) {
        func_02096444(1, 0, a0);
        if (func_02096258()) {
            return FALSE;
        }
    } else if (F8(0x15) == 3) {
        func_02093f80(6, -80410);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
