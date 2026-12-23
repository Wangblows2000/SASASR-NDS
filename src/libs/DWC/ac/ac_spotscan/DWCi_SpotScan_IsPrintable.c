#include <nitro/types.h>

#pragma thumb on
BOOL DWCi_SpotScan_IsPrintable(const u8 *s) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (s[i] < 0x20 || s[i] > 0x7e) {
            return FALSE;
        }
    }
    return TRUE;
}
#pragma thumb reset
