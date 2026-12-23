/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_oam[];
s32 DC_FlushRange();
s32 GX_LoadOAM();
s32 GXS_LoadOAM();

void DWCUtilOam_UploadTask(void) {
    DC_FlushRange(*(u32 *)sWork_util_oam, 0x800);
    GX_LoadOAM(*(u32 *)sWork_util_oam, 0, ((u32)0x800 >> 1));
    GXS_LoadOAM((*(u32 *)sWork_util_oam + ((u32)0x800 >> 1)), 0, ((u32)0x800 >> 1));
}

#pragma thumb reset
