#include <nitro/types.h>
#include <w29/snd36c.h>

#pragma thumb on

void DWCUtilStepBar_SlideOutArrow2Task(void *task);

void DWCUtilStepBar_SlideOutStep3Task(void *task) {
    s32 y;
    s32 x;
    UnkStruct_0212036c *d = &sState_util_step_bar;
    DWCUtilObj_GetPosition(d->f4[4], 0, &y, &x);
    y -= 8;
    if (y > 0x98) {
        DWCUtilObj_SetPosition(d->f4[4], -1, y, 0x21);
        return;
    }
    y = 0x98;
    DWCUtilObj_SetPosition(d->f4[4], -1, y, 0x21);
    DWCUtilTask_SetFunction(task, DWCUtilStepBar_SlideOutArrow2Task);
}

#pragma thumb reset
