#include <nitro/types.h>
#include "w49/alarm.h"

extern u8 OS_IRQTable[];
u32 OS_DisableIrqMask(u32 mask);

#pragma thumb on

void OSi_ArrangeTimer(void) {
    u64 now;
    W49Alarm *next;
    W49AlarmHandler handler;
    W49Alarm *alarm;
    *(volatile u16 *)0x04000106 = 0;
    OS_DisableIrqMask(0x10);
    *(u32 *)((u32)OS_IRQTable + 0x3ff8) |= 0x10;
    now = OS_GetTick();
    alarm = OSi_UseAlarm.head;
    if (!alarm) {
        return;
    }
    if (now < alarm->fire) {
        OSi_SetTimer(alarm);
        return;
    }
    next = alarm->next;
    OSi_UseAlarm.head = next;
    if (!next) {
        OSi_UseAlarm.tail = 0;
    } else {
        next->prev = 0;
    }
    handler = alarm->handler;
    if (alarm->period == 0) {
        alarm->handler = 0;
    }
    if (handler) {
        handler(alarm->arg);
    }
    if (alarm->period != 0) {
        alarm->handler = handler;
        OSi_InsertAlarm(alarm, 0);
    }
    if (OSi_UseAlarm.head) {
        OSi_SetTimer(OSi_UseAlarm.head);
    }
}

#pragma thumb reset
