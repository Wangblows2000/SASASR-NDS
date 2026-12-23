#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

extern u8 kCells_util_step_bar[][5];
extern u8 kPalettes_util_step_bar[][5];
u32 DWCUtilObj_GetOam(u32 h, s32 a);
void DWCUtilCell_CopyToOam(s32 a, s32 b, u32 c);
void DWCUtilObj_SetPriority(u32 h, s32 a, s32 b);
void DWCUtilObj_SetModeAndPalette(u32 h, s32 a, s32 b, s32 c);
void DWCUtilStepBar_LoadPicture(s32 sel);

void DWCUtilStepBar_SetStep(s32 sel) {
    s32 i;
    for (i = 0; i < 5; i += 2) {
        DWCUtilCell_CopyToOam(1, kCells_util_step_bar[sel][i], DWCUtilObj_GetOam(sState_util_step_bar.f4[i], 0));
        DWCUtilObj_SetPriority(sState_util_step_bar.f4[i], -1, 0);
        DWCUtilObj_SetPosition(sState_util_step_bar.f4[i], -1, kPositions_util_step_bar[i].a, kPositions_util_step_bar[i].b);
        DWCUtilObj_SetModeAndPalette(sState_util_step_bar.f4[i], -1, 0, kPalettes_util_step_bar[sel][i]);
    }
    DWCUtilStepBar_LoadPicture(sel);
}

#pragma thumb reset
