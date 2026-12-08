#include <nitro/types.h>

#pragma thumb on

BOOL func_02074d10(u32 *p, u32 v, s32 shift, u32 mask) {
    if (~mask & v) {
        return FALSE;
    }
    *p = (*p & ~(mask << shift)) | (v << shift);
    return TRUE;
}

#pragma thumb reset
