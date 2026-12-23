/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sFades_util_fade[];
void DWCUtilFade_TimerTask();
s32 DWCUtilTask_Add();

s32 DWCUtilFade_StartTimer(s32 p0) {
    s32 t0 = *(u32 *)sFades_util_fade;
    if (*(u8 *)((u8 *)*(u32 *)sFades_util_fade + 0x9) != 0) {
        return 0;
    }
    s32 t1 = DWCUtilTask_Add(1, (u32)DWCUtilFade_TimerTask, t0, 0xc8);
    *(u32 *)t0 = t1;
    *(u16 *)((u8 *)t0 + 0x4) = 0;
    *(u16 *)((u8 *)t0 + 0x6) = p0;
    *(u8 *)((u8 *)t0 + 0x9) = 1;
    return 1;
}

#pragma thumb reset
