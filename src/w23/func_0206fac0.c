#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

void func_020d5074(u32 val, void *dst, u32 n);
u8 func_0206fbb4(u8 *o);
u8 func_0206fd50(void);
u8 func_0206fdcc(u8 *o);
u8 func_0206fbfc(u8 *o);

BOOL func_0206fac0(s32 mode) {
    u8 *o = (u8 *)func_0206f1cc(0x10);
    switch (mode) {
    case 0:
        func_020d5074(0, o + 0x300, 0x144);
        o[0xd10] = func_0206fbb4(o);
        break;
    case 1:
        o[0xd10] = func_0206fd50();
        o[0xd0f] = func_0206fdcc(o);
        if (o[0xd10] == 0) {
            return FALSE;
        }
        break;
    case 2:
        func_020d5074(0, o + 0x300, 0x144);
        o[0xd0f] = 0;
        o[0xd10] = func_0206fbfc(o);
        if (o[0xd10] == 0) {
            return FALSE;
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
