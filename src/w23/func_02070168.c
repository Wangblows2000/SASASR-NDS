#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u32 func_0206f250(void);
s32 func_020b53b4(void);
u32 func_020b5468(void);
u32 func_02070368(u8 *o);
u32 func_02070718(u8 *o, u32 st);
u32 func_020703fc(u8 *o);
u32 func_02070490(u8 *o);
u32 func_020705b4(u8 *o);
void func_0206f268(s32 st);

u32 func_02070168(void) {
    u8 *o = (u8 *)func_0206f1cc(0x10);
    u32 st = func_0206f250();
    s32 m = func_020b53b4();
    if (st == 2 && m == 3) {
        u32 v = func_020b5468();
        s32 i;
        for (i = 0; i <= 12; i++) {
            if ((0x1000 >> i) & v) {
                break;
            }
        }
        *(u16 *)(o + 0xd1e) = 13 - i;
        *(u16 *)(o + 0xd22) = 300;
        *(u16 *)(o + 0xd24) = 150;
        st = func_02070368(o);
    } else if (st == 6) {
        st = func_02070718(o, st);
    } else if (m == 3 || m == 6) {
        st = func_02070718(o, st);
        if (st == 7) {
        } else if (st == 3) {
            st = func_020703fc(o);
        } else if (st == 4) {
            st = func_02070490(o);
        } else if (st == 5) {
            st = func_020705b4(o);
        }
    } else if (m == 11) {
        func_0206f268(0);
        return 0x11;
    } else if (m > 11) {
        func_0206f268(4);
        return 0x11;
    }
    return st;
}

#pragma thumb reset
