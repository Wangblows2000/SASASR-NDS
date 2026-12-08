#include <nitro/types.h>

s32 func_020b899c(s32 s);
s32 func_020b89bc(s32 s);

#pragma thumb on

BOOL func_020b8154(s32 s) {
    if (s >= 0 && func_020b899c(s) && func_020b89bc(s) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
