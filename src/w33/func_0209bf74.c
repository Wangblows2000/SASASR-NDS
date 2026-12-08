#include <nitro/types.h>

#pragma thumb on

s32 func_0209be0c(s32 s, s32 level, s32 opt, const void *val, s32 len);

BOOL func_0209bf74(s32 s, s32 val) {
    if (func_0209be0c(s, 0xffff, 0x1002, &val, 4) != -1) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
