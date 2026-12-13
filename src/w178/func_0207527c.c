#include <nitro/types.h>

BOOL func_020751a8(void *p);

#pragma thumb on
BOOL func_0207527c(u8 *o) {
    if (func_020751a8(o + 0x10) && *(s32 *)(o + 0x1c) > 0) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
