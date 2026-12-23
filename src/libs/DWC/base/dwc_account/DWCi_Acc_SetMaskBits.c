#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_Acc_SetMaskBits(u32 *p, u32 v, s32 shift, u32 mask) {
    if (~mask & v) {
        return FALSE;
    }
    *p = (*p & ~(mask << shift)) | (v << shift);
    return TRUE;
}

#pragma thumb reset
