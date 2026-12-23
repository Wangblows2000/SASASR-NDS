#include <nitro/types.h>

typedef struct {
    void (*cb)(void *arg);   /* 0x00 */
    void *arg;               /* 0x04 */
    u32 _8;
    u32 frame;               /* 0x0c */
    s16 line;                /* 0x10 */
    u8 _12[0x1c - 0x12];
    u32 periodic;            /* 0x1c */
    u32 _20;
    u32 cancel;              /* 0x24 */
} UnkVAlarm_020d82ac;

typedef struct {
    u32 _0;
    u32 _4;
    u32 frame;               /* 0x08 */
    UnkVAlarm_020d82ac *head;/* 0x0c */
} UnkVQueue_020d82ac;

extern u32 OS_IRQTable[];
extern UnkVQueue_020d82ac OSi_UseVAlarm;
void OS_DisableIrqMask(u32 mask);
void OS_ResetRequestIrqMask(u32 mask);
s32 OSi_GetVFrame(s32 line);
s32 OSi_CompareVCount(UnkVAlarm_020d82ac *a, s32 frame, u32 line);
void OSi_SetNextVAlarm(UnkVAlarm_020d82ac *a);
void OSi_DetachVAlarm(UnkVAlarm_020d82ac *a);
void OSi_InsertVAlarm(UnkVAlarm_020d82ac *a);

#define REG_DISPSTAT (*(vu16 *)0x04000004)
#define REG_VCOUNT (*(vu16 *)0x04000006)

#pragma thumb on
void OSi_VAlarmHandler(void) {
    UnkVAlarm_020d82ac *a;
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
    while ((a = OSi_UseVAlarm.head) != NULL) {
        line = REG_VCOUNT;
        frame = OSi_GetVFrame(line);
        switch (OSi_CompareVCount(a, frame, line)) {
        case 0:
            OSi_SetNextVAlarm(a);
            line = REG_VCOUNT;
            if (a->line != line || a->frame != frame) {
                return;
            }
            OS_DisableIrqMask(4);
            REG_DISPSTAT &= 0xffdf;
            OS_ResetRequestIrqMask(4);
        case 1:
            cb = a->cb;
            OSi_DetachVAlarm(a);
            a->cb = NULL;
            if (cb != NULL) {
                cb(a->arg);
            }
            if (a->periodic == 0 || a->cancel != 0) {
                break;
            }
            a->cb = cb;
            goto reinsert;
        case 2:
            OSi_DetachVAlarm(a);
        reinsert:
            a->frame = OSi_UseVAlarm.frame + 1;
            OSi_InsertVAlarm(a);
            break;
        }
    }
}
#pragma thumb reset
