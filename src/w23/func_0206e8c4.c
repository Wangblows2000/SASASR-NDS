#include <nitro/types.h>

#pragma thumb on

s32 func_0206f250(void);
u8 *func_0206f1cc(s32 mask);
s32 func_0206e8ec(void);
s32 func_0206e9b8(void);

s32 func_0206e8c4(void) {
    s32 r = func_0206f250();
    func_0206f1cc(0x10);
    switch (r) {
    case 7:
        r = func_0206e8ec();
        break;
    case 8:
        r = func_0206e9b8();
        break;
    }
    return r;
}

#pragma thumb reset
