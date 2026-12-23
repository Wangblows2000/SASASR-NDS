#include <nitro/types.h>

BOOL DWCi_Acc_IsValidLoginId(void *p);

#pragma thumb on
BOOL DWC_CheckHasProfile(u8 *o) {
    if (DWCi_Acc_IsValidLoginId(o + 0x10) && *(s32 *)(o + 0x1c) > 0) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
