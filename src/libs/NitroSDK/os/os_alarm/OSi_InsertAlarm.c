#include <nitro/types.h>

typedef struct UnkAlarm_020d7ef8 {
    u8 _0[0xc];
    u64 fire;                         /* 0x0c */
    struct UnkAlarm_020d7ef8 *prev;   /* 0x14 */
    struct UnkAlarm_020d7ef8 *next;   /* 0x18 */
    u64 period;                       /* 0x1c */
    u64 start;                        /* 0x24 */
} UnkAlarm_020d7ef8;

typedef struct {
    u32 _0;
    UnkAlarm_020d7ef8 *head;
    UnkAlarm_020d7ef8 *tail;
} UnkQueue_020d7ef8;

extern UnkQueue_020d7ef8 OSi_UseAlarm;
u64 OS_GetTick(void);
void OSi_SetTimer(UnkAlarm_020d7ef8 *a);
u64 _ll_udiv(u64 a, u64 b);

#pragma thumb on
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
    for (p = OSi_UseAlarm.head; p != NULL; p = p->next) {
        if ((s64)(fire - p->fire) < 0) {
            a->prev = p->prev;
            p->prev = a;
            a->next = p;
            if (a->prev != NULL) {
                a->prev->next = a;
            } else {
                OSi_UseAlarm.head = a;
                OSi_SetTimer(a);
            }
            return;
        }
    }
    a->next = NULL;
    prev = OSi_UseAlarm.tail;
    OSi_UseAlarm.tail = a;
    a->prev = prev;
    if (prev != NULL) {
        prev->next = a;
    } else {
        OSi_UseAlarm.tail = a;
        OSi_UseAlarm.head = a;
        OSi_SetTimer(a);
    }
}
#pragma thumb reset
