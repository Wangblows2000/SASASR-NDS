#include <nitro/types.h>

#pragma thumb on

s32 func_0205b968(s32 p0, s32 p1, u8 *p2);

BOOL func_0205d1fc(s32 p0, s32 p1, u32 *p2) {
    u32 t = *p2;
    if (func_0205b968(p0, p1, (u8 *)&t)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
