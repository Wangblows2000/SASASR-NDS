#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

void DWCUtilStepBar_SlideOutArrow1Task(void *task);

void DWCUtilStepBar_SlideOutStep2Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition(sState_util_step_bar.f4[2], 0, &y, &x);
    y -= 8;
    if (y > 0x50) {
        for (i = 2; i < 5; i++) {
            DWCUtilObj_SetPosition(sState_util_step_bar.f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x50;
    for (i = 2; i < 5; i++) {
        DWCUtilObj_SetPosition(sState_util_step_bar.f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, DWCUtilStepBar_SlideOutArrow1Task);
}

#pragma thumb reset
