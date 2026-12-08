#include <nitro/types.h>

#pragma thumb on

void func_0206f518(void);
BOOL func_0206f7f0(void);
u8 func_0206ef0c(void);
s32 func_020b53b4(void);
void func_02075758(s32 a, s32 b);

BOOL func_0206f8fc(void) {
    u8 v;
    func_0206f518();
    if (func_0206f7f0()) {
        v = func_0206ef0c();
    if (v == 0xff || v > 0x63) {
        v = 0x63;
    }
    if (func_020b53b4() == 0xb) {
        func_02075758(9, -0xd674 - v);
    } else {
        func_02075758(8, -0xd2f0 - v);
    }
    return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
