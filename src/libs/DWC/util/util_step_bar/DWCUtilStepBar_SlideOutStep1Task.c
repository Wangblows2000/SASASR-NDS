#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

extern u32 *data_02120370;
void DWCUtilTask_DeleteLater(s32 a, void *task);
void DWCUtilObj_Destroy(u32 h);
void DWCUtilHeap_FreeAndClear(void *p);

void DWCUtilStepBar_SlideOutStep1Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition(sState_util_step_bar.f4[0], 0, &y, &x);
    y -= 8;
    for (i = 0; i < 5; i++) {
        DWCUtilObj_SetPosition(sState_util_step_bar.f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    if (y <= 0x1d6 && y >= 0x100) {
        DWCUtilTask_DeleteLater(0, task);
        for (i = 0; i < 5; i++) {
            DWCUtilObj_Destroy(sState_util_step_bar.f4[i]);
        }
        DWCUtilHeap_FreeAndClear(&data_02120370);
    }
}

#pragma thumb reset
