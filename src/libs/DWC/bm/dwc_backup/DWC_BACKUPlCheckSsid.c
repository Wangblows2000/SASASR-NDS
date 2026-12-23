#include <nitro/types.h>

#pragma thumb on
BOOL DWC_BACKUPlCheckSsid(const u8 *s) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (s[i] != 0) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
