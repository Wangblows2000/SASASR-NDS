/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wcmCpsifw[];

s32 WCMi_GetCpsifWork(void) {
    return (s32)wcmCpsifw;
}

#pragma thumb reset
