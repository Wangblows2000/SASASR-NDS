// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOverlayTableMode_sha1[];
void MATHi_SHA1ProcessBlockForOverlay();
void DGTi_hash2_arm4_small();
extern u8 sProcessBlockFunc_sha1[];

s32 MATHi_SetOverlayTableMode(s32 p0) {
    s32 t0 = *(u32 *)sOverlayTableMode_sha1;
    *(u32 *)sOverlayTableMode_sha1 = p0;
    s32 v1 = (s32)sOverlayTableMode_sha1;
    if ((s32)p0 != 0) {
        v1 = (s32)(u32)MATHi_SHA1ProcessBlockForOverlay;
    } else {
        v1 = (s32)(u32)DGTi_hash2_arm4_small;
    }
    *(u32 *)sProcessBlockFunc_sha1 = v1;
    return t0;
}

#pragma thumb reset
