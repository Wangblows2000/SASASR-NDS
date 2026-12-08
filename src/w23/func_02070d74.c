#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u32 func_0206f250(void);
s32 func_020b53b4(void);
u32 func_02070e10(u8 *o);
u32 func_02070e50(u8 *o);
u32 func_02070ec4(void);
u32 func_02070ee4(u8 *o);
u32 func_02070f5c(u8 *o);
u32 func_02070f78(void);
void func_02072ed8(void);
void func_02072e60(void);

u32 func_02070d74(void) {
    u32 st = func_0206f250();
    u8 *o = (u8 *)func_0206f1cc(0x10);
    if (func_020b53b4() == 9) {
        switch (st) {
        case 10:
            st = func_02070e10(o);
            break;
        case 12:
            st = func_02070e50(o);
            break;
        case 13:
            st = func_02070ec4();
            break;
        case 14:
            st = func_02070ee4(o);
            break;
        case 15:
            st = func_02070f5c(o);
            break;
        case 11:
            st = func_02070f78();
            break;
        }
    } else {
        switch (st) {
        case 15:
            st = func_02070f5c(o);
            break;
        case 11:
            st = func_02070f78();
            break;
        case 14:
            func_02072ed8();
            func_02072e60();
        default:
            (o + o[0xd13] * 4)[0x444] = 2;
            st = 0xb;
            break;
        }
    }
    return st;
}

#pragma thumb reset
