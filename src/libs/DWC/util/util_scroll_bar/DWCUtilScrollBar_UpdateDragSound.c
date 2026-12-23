#include <nitro/types.h>
#include <w29/snd35c.h>

#pragma thumb on

s32 FX_DivS32(s32 a, s32 b);
void DWCUtilSound_SetVolume(s32 v);
void DWCUtilSound_SetPitch(s32 a, s32 b);

void DWCUtilScrollBar_UpdateDragSound(s32 v) {
    s32 d = sScrollBar_util_scroll_bar->f1a - v;
    s32 vol;
    s32 pan;
    if (d < 0) {
        d = -d;
    }
    if (d < 2) {
        vol = 0;
    } else if (d < 6) {
        vol = FX_DivS32(0x7f, 6 - d);
    } else {
        vol = 0x7f;
    }
    DWCUtilSound_SetVolume(vol);
    if (d < 2) {
        pan = -0x100;
    } else if (d < 6) {
        pan = FX_DivS32(0x200, 6 - d) - 0x100;
    } else {
        pan = 0x100;
    }
    DWCUtilSound_SetPitch(0xffff, pan);
}

#pragma thumb reset
