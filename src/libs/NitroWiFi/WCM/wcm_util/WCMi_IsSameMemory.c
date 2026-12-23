#include <nitro/types.h>

#pragma thumb on

BOOL WCMi_IsSameMemory(const u8 *a, const u8 *b, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
