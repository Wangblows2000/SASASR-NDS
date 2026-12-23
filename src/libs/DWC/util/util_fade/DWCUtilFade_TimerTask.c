/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilTask_DeleteLater();

void DWCUtilFade_TimerTask(s32 p0, u8 *p1) {
    *(u16 *)((u8 *)p1 + 0x4) = (*(s16 *)((u8 *)p1 + 4) + 0x1);
    s32 t0 = *(s16 *)((u8 *)p1 + 4);
    if (t0 >= *(u16 *)((u8 *)p1 + 0x6)) {
        *(u8 *)((u8 *)p1 + 0x9) = 0;
        DWCUtilTask_DeleteLater(1, p0, p0, t0);
    }
}

#pragma thumb reset
