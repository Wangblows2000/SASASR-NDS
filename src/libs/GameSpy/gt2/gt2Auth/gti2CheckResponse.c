#include <nitro/types.h>

#pragma thumb on

BOOL gti2CheckResponse(const u8 *a, const u8 *b) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (i != 0 && i != 0xd && a[i] != b[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
