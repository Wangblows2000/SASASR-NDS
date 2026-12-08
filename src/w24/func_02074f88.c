#include <nitro/types.h>

#pragma thumb on

u64 func_02074f18(u32 id, u32 key, s32 mode);

BOOL func_02074f88(u64 v, u32 key, s32 mode) {
    BOOL ret = FALSE;
    if ((s32)(v & 0xffffffff) <= 0) {
        return ret;
    }
    if (func_02074f18(v & 0xffffffff, key, mode) == v) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
