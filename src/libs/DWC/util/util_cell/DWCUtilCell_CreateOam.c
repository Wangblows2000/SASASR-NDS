/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilOam_Alloc();
s32 DWCUtilCell_CopyToOam();

s32 DWCUtilCell_CreateOam(s32 p0, s32 p1) {
    s32 t0 = DWCUtilOam_Alloc();
    DWCUtilCell_CopyToOam(p0, p1, t0);
    return t0;
}

#pragma thumb reset
