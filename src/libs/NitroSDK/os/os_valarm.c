#include <nitro/types.h>
#include "libs/NitroSDK/os/os_valarm.h"
#include "engine/Graphics/Display.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkVQueue_020d82ac UnkVQueue_020d82ac;

struct UnkVQueue_020d82ac {
    u32 _0;
    u32 _4;
    u32 frame;               /* 0x08 */
    OSiVAlarm *head;/* 0x0c */
};

#pragma thumb on

void OS_InitVAlarm(void) {
    if (*(u16 *)((u8 *)&OSi_UseVAlarm) == 0) {
        *(u16 *)((u8 *)&OSi_UseVAlarm) = 1;
        *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0xc) = 0;
        *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0x10) = 0;
        OS_DisableIrqMask(4);
        *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0x8) = 0;
        *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0x4) = 0;
    }
}

void OSi_InsertVAlarm(OSiVAlarm *alarm) {
    OSiVAlarm *p;
    OSiVAlarm *prev;
    for (p = (OSiVAlarm *)OSi_UseVAlarm.head; p; p = p->next) {
        if (p->frame < alarm->frame) {
            continue;
        }
        if (p->frame == alarm->frame && p->fire <= alarm->fire) {
            continue;
        }
        prev = p->prev;
        alarm->prev = prev;
        alarm->next = p;
        p->prev = alarm;
        if (prev) {
            prev->next = alarm;
        } else {
            OSi_UseVAlarm.head = (W49VAlarm *)alarm;
            ((void (*)(void))OSi_SetNextVAlarm)();
        }
        return;
    }
    OSi_AppendVAlarm((u8 *)alarm);
}

void OSi_AppendVAlarm(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0x10);
    *(u32 *)((u8 *)p0 + 0x14) = t0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0x10) = (u32)p0;
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x18) = (u32)p0;
        return;
    }
    *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0xc) = (u32)p0;
    ((s32 (*)())OSi_SetNextVAlarm)(p0, ((u8 *)&OSi_UseVAlarm), 0, t0);
}

void OSi_DetachVAlarm(u8 *p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
        s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x14) = t0;
        } else {
            *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0x10) = t0;
        }
        if (t0 != 0) {
            *(u32 *)((u8 *)t0 + 0x18) = t1;
            return;
        }
        *(u32 *)((u8 *)((u8 *)&OSi_UseVAlarm) + 0xc) = t1;
    }
}

void OS_CreateVAlarm(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
}

void OS_SetVAlarm(OSiVAlarm *alarm, s16 fire, s16 delay, W49VAlarmHandler handler, void *arg) {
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

void OSi_SetNextVAlarm(s32 p0) {
    OS_SetIrqFunction(4, (IrqFn_w48)(u32)OSi_VAlarmHandler);
    s16 t0 = *(s16 *)((u8 *)p0 + 0x10);
    GX_SetVCountEqVal(t0);
    u16 t1 = *(volatile u16 *)0x4000004;
    *(volatile u16 *)0x4000004 = (0x20 | t1);
    ((s32 (*)())OS_EnableIrqMask)(4, t1, 0x4000004);
}

#pragma thumb reset

#define REG_DISPSTAT (*(vu16 *)0x04000004)
#define REG_VCOUNT (*(vu16 *)0x04000006)

#pragma thumb on
void OSi_VAlarmHandler(void) {
    OSiVAlarm *a;
    u32 line;
    s32 frame;
    void (*cb)(void *);

    OS_DisableIrqMask(4);
    REG_DISPSTAT &= 0xffdf;
    *(vu32 *)((u8 *)OS_IRQTable + 0x3ff8) |= 4;
    {
        u16 v = REG_DISPSTAT;
        OSi_GetVFrame((((v >> 8) & 0xff) | ((v << 1) & 0x100)) - 1);
    }
    while ((a = (*(UnkVQueue_020d82ac *)&OSi_UseVAlarm).head) != NULL) {
        line = REG_VCOUNT;
        frame = OSi_GetVFrame(line);
        switch (OSi_CompareVCount(a, frame, line)) {
        case 0:
            OSi_SetNextVAlarm((s32)a);
            line = REG_VCOUNT;
            if (a->fire != line || a->frame != frame) {
                return;
            }
            OS_DisableIrqMask(4);
            REG_DISPSTAT &= 0xffdf;
            OS_ResetRequestIrqMask(4);
        case 1:
            cb = a->handler;
            ((void (*)(OSiVAlarm *))OSi_DetachVAlarm)(a);
            a->handler = NULL;
            if (cb != NULL) {
                cb(a->arg);
            }
            if (a->period == 0 || a->canceled != 0) {
                break;
            }
            a->handler = cb;
            goto reinsert;
        case 2:
            ((void (*)(OSiVAlarm *))OSi_DetachVAlarm)(a);
        reinsert:
            a->frame = (*(UnkVQueue_020d82ac *)&OSi_UseVAlarm).frame + 1;
            OSi_InsertVAlarm(a);
            break;
        }
    }
}

s32 OSi_CompareVCount(OSiVAlarm *alarm, u32 frame, s32 vcount) {
    s32 df = frame - alarm->frame;
    s32 dv = vcount - alarm->fire;
    if (df < 0 || (df == 0 && dv < 0)) {
        return 0;
    }
    if (dv < 0) {
        dv += 0x107;
    }
    if (dv <= alarm->delay) {
        return 1;
    }
    return 2;
}

u32 OSi_GetVFrame(s32 vcount) {
    u32 enabled = OS_DisableInterrupts();
    if (vcount < OSi_UseVAlarm.prevVCount) {
        OSi_UseVAlarm.frameCount++;
    }
    OSi_UseVAlarm.prevVCount = vcount;
    OS_RestoreInterrupts(enabled);
    return OSi_UseVAlarm.frameCount;
}

#pragma thumb reset

