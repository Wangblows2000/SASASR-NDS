/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetWcmErrorCode(void) {
    return -6;
}

#pragma thumb reset
