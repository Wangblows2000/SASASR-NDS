/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRomFatInterface_fs_romfat[];
s32 FSi_RomFatGetFilePosition();

s32 FSi_GetRomFatFilePosition(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x24);
    s32 v2 = 0;
    if (t1 == (s32)sRomFatInterface_fs_romfat) {
        s32 t3 = FSi_RomFatGetFilePosition(t0, p0, p1, t1);
        s32 v4 = v2;
        if (t3 == 0) {
            v4 = 1;
        }
        v2 = v4;
    }
    return v2;
}

#pragma thumb reset
