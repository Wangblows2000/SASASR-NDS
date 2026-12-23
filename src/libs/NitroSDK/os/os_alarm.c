#include <nitro/types.h>
#include "libs/NitroSDK/os/os_alarm.h"
#include "engine/Graphics/Display.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_timer.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkQueue_020d7ef8 UnkQueue_020d7ef8;
typedef struct W49AlarmQueue W49AlarmQueue;

struct W49AlarmQueue {
    u32 f0;            /* 0x00 */
    OSiAlarm *head;    /* 0x04 */
    OSiAlarm *tail;    /* 0x08 */
};

struct UnkQueue_020d7ef8 {
    u32 _0;
    UnkAlarm_020d7ef8 *head;
    UnkAlarm_020d7ef8 *tail;
};

#pragma thumb on

void OSi_SetTimer(OSiAlarm *alarm) {
    u64 now = OS_GetTick();
    s64 delta;
    u16 count = 0;
    *(volatile u16 *)0x04000106 = 0;
    delta = alarm->fire - now;
    OSi_EnterTimerCallback(1, (u32)OSi_AlarmHandler, 0);
    if (delta < 0) {
        count = 0xfffe;
    } else if (delta < 0x10000) {
        count = (u16)~delta;
    }
    *(volatile u16 *)0x04000104 = count;
    *(volatile u16 *)0x04000106 = 0xc1;
    OS_EnableIrqMask(0x10);
}

void OS_InitAlarm(void) {
    if (*(u16 *)OSi_UseAlarm == 0) {
        *(u16 *)OSi_UseAlarm = 1;
        OSi_SetTimerReserved(1);
        *(u32 *)((u8 *)OSi_UseAlarm + 0x4) = 0;
        *(u32 *)((u8 *)OSi_UseAlarm + 0x8) = 0;
        OS_DisableIrqMask(0x10);
    }
}

s32 OS_IsAlarmAvailable(void) {
    return *(u16 *)OSi_UseAlarm;
}

void OS_CreateAlarm(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

void OSi_InsertAlarm(UnkAlarm_020d7ef8 *a, u64 fire) {
    UnkAlarm_020d7ef8 *p;
    UnkAlarm_020d7ef8 *prev;

    if (a->period != 0) {
        u64 now = OS_GetTick();
        fire = a->start;
        if (fire < now) {
            u64 period = a->period;
            fire += period * (_ll_udiv(now - fire, period) + 1);
        }
    }
    a->fire = fire;
    for (p = (*(UnkQueue_020d7ef8 *)OSi_UseAlarm).head; p != NULL; p = p->next) {
        if ((s64)(fire - p->fire) < 0) {
            a->prev = p->prev;
            p->prev = a;
            a->next = p;
            if (a->prev != NULL) {
                a->prev->next = a;
            } else {
                (*(UnkQueue_020d7ef8 *)OSi_UseAlarm).head = a;
                OSi_SetTimer((OSiAlarm *)a);
            }
            return;
        }
    }
    a->next = NULL;
    prev = (*(UnkQueue_020d7ef8 *)OSi_UseAlarm).tail;
    (*(UnkQueue_020d7ef8 *)OSi_UseAlarm).tail = a;
    a->prev = prev;
    if (prev != NULL) {
        prev->next = a;
    } else {
        (*(UnkQueue_020d7ef8 *)OSi_UseAlarm).tail = a;
        (*(UnkQueue_020d7ef8 *)OSi_UseAlarm).head = a;
        OSi_SetTimer((OSiAlarm *)a);
    }
}

void OS_SetAlarm(OSiAlarm *alarm, u64 tick, W49AlarmHandler handler, void *arg) {
    u32 enabled;
    if (!alarm || alarm->handler) {
        OS_Terminate();
    }
    enabled = OS_DisableInterrupts();
    alarm->period = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm((UnkAlarm_020d7ef8 *)alarm, tick + OS_GetTick());
    OS_RestoreInterrupts(enabled);
}

void OS_SetPeriodicAlarm(OSiAlarm *alarm, u64 start, u64 period, W49AlarmHandler handler, void *arg) {
    u32 enabled;
    if (!alarm || alarm->handler) {
        OS_Terminate();
    }
    enabled = OS_DisableInterrupts();
    alarm->period = period;
    alarm->start = start;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm((UnkAlarm_020d7ef8 *)alarm, 0);
    OS_RestoreInterrupts(enabled);
}

void OS_CancelAlarm(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)p0;
    if (t1 == 0) {
        ((s32 (*)())OS_RestoreInterrupts)(t0, t1);
        return;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
    if (t2 == 0) {
        *(u32 *)((u8 *)OSi_UseAlarm + 0x8) = *(u32 *)((u8 *)p0 + 0x14);
    } else {
        *(u32 *)((u8 *)t2 + 0x14) = *(u32 *)((u8 *)p0 + 0x14);
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x14);
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0x18) = t2;
    } else {
        *(u32 *)((u8 *)OSi_UseAlarm + 0x4) = t2;
        if (t2 != 0) {
            ((s32 (*)())OSi_SetTimer)(t2, OSi_UseAlarm);
        }
    }
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    ((s32 (*)())OS_RestoreInterrupts)(t0);
}

#pragma thumb reset

// asm: hand-written push {r0,lr} call wrapper (stack alignment)

asm void OSi_AlarmHandler(void) {
    stmdb sp!, {r0, lr}
    bl OSi_ArrangeTimer
    ldmia sp!, {r0, lr}
    bx lr
}

#pragma thumb on

void OSi_ArrangeTimer(void) {
    u64 now;
    OSiAlarm *next;
    W49AlarmHandler handler;
    OSiAlarm *alarm;
    *(volatile u16 *)0x04000106 = 0;
    OS_DisableIrqMask(0x10);
    *(u32 *)((u32)OS_IRQTable + 0x3ff8) |= 0x10;
    now = OS_GetTick();
    alarm = (*(W49AlarmQueue *)OSi_UseAlarm).head;
    if (!alarm) {
        return;
    }
    if (now < alarm->fire) {
        OSi_SetTimer(alarm);
        return;
    }
    next = (OSiAlarm *)alarm->next;
    (*(W49AlarmQueue *)OSi_UseAlarm).head = next;
    if (!next) {
        (*(W49AlarmQueue *)OSi_UseAlarm).tail = 0;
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
        OSi_InsertAlarm((UnkAlarm_020d7ef8 *)alarm, 0);
    }
    if ((*(W49AlarmQueue *)OSi_UseAlarm).head) {
        OSi_SetTimer((*(W49AlarmQueue *)OSi_UseAlarm).head);
    }
}

#pragma thumb reset

