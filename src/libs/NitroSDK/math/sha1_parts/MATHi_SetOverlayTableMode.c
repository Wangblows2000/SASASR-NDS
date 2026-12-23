// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/NitroSDK/math/sha1.h"
#include "libs/NitroSDK/math/sha1_arm4.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 MATHi_SetOverlayTableMode(s32 p0) {
    s32 t0 = *(u32 *)sOverlayTableMode_sha1;
    *(u32 *)sOverlayTableMode_sha1 = p0;
    s32 v1 = (s32)sOverlayTableMode_sha1;
    if ((s32)p0 != 0) {
        v1 = (s32)(u32)MATHi_SHA1ProcessBlockForOverlay;
    } else {
        v1 = (s32)(u32)DGTi_hash2_arm4_small;
    }
    *(u32 *)((u8 *)&sProcessBlockFunc_sha1) = v1;
    return t0;
}

#pragma thumb reset
