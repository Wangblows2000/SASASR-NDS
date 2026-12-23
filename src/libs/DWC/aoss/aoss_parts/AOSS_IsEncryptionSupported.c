#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 AOSS_IsEncryptionSupported(s32 p0) {
    s32 v0 = 0;
    if (((s32)p0 & 0x10) != 0) {
        v0 = 1;
    }
    return v0;
}

#pragma thumb reset
