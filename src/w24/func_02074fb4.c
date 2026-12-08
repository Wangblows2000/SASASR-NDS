#include <nitro/types.h>

#pragma thumb on

BOOL func_02074f88(u64 v, u32 key, s32 mode);

u32 func_02074fb4(u64 v, u32 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (func_02074f88(v, key, i)) {
            return v & 0xffffffff;
        }
    }
    return 0;
}

#pragma thumb reset
