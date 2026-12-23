#include <nitro/types.h>
#include "w49/valarm.h"

u32 OSi_GetVFrame(s32 vcount);
void OSi_InsertVAlarm(W49VAlarm *alarm);

#pragma thumb on

void OS_SetVAlarm(W49VAlarm *alarm, s16 fire, s16 delay, W49VAlarmHandler handler, void *arg) {
    u32 enabled = OS_DisableInterrupts();
    s32 vcount;
    u32 frame;
    if (!alarm || alarm->handler) {
        OS_Terminate();
    }
    vcount = *(volatile u16 *)0x04000006;
    frame = OSi_GetVFrame(vcount);
    alarm->period = FALSE;
    alarm->fire = fire;
    if (fire <= vcount) {
        frame++;
    }
    alarm->frame = frame;
    alarm->delay = delay;
    alarm->arg = arg;
    alarm->canceled = FALSE;
    alarm->handler = handler;
    OSi_InsertVAlarm(alarm);
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
