/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WFS_ReplaceRomArchive();
extern u8 sWFSiWork[];

void WFSi_ChildReadyCallback(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        WFS_ReplaceRomArchive();
        *(u32 *)sWFSiWork = 2;
        s32 t0 = *(u32 *)((u8 *)sWFSiWork + 0x4);
        if (t0 != 0) {
            ((s32 (*)())t0)(0, t0);
        }
    }
}

#pragma thumb reset
