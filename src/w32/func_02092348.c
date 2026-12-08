#include <nitro/types.h>

#pragma thumb on

BOOL func_02075744(void);
u8 *func_020996c0(void);
s32 func_020918f8(void);

BOOL func_02092348(void) {
    if (func_02075744()) {
        return FALSE;
    }
    if (func_020996c0() == NULL || func_020918f8() != 4 || func_020996c0()[0x62a] != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
