#include <nitro/types.h>
#include "w49/alarm.h"

#pragma thumb on

void OS_SetPeriodicAlarm(W49Alarm *alarm, u64 start, u64 period, W49AlarmHandler handler, void *arg) {
    u32 enabled;
    if (!alarm || alarm->handler) {
        OS_Terminate();
    }
    enabled = OS_DisableInterrupts();
    alarm->period = period;
    alarm->start = start;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, 0);
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
