#include <nitro/types.h>

#pragma thumb on

BOOL maccmp(const u16 *a, const u16 *b) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (*a++ != *b++) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
