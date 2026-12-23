#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Noise_SetParameter(s32 p0, s32 p1, u8 *p2);

BOOL iSAL2_SounderGroup_SetParameter(s32 p0, s32 p1, u32 *p2) {
    u32 t = *p2;
    if (iSAL2_Noise_SetParameter(p0, p1, (u8 *)&t)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
