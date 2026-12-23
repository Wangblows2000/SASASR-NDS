#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

void DWCUtilStepBar_EndSlideInTask(void *task);

void DWCUtilStepBar_SlideInStep3Task(void *task) {
    s32 y;
    s32 x;
    UnkStruct_0212036c *d = &sState_util_step_bar;
    DWCUtilObj_GetPosition(d->f4[4], 0, &y, &x);
    y += 8;
    if (y < 0xb0 || y > 0x100) {
        DWCUtilObj_SetPosition(sState_util_step_bar.f4[4], -1, y, 0x21);
        return;
    }
    y = 0xb0;
    DWCUtilObj_SetPosition(d->f4[4], -1, y, 0x21);
    DWCUtilTask_SetFunction(task, DWCUtilStepBar_EndSlideInTask);
}

#pragma thumb reset
