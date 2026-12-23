#ifndef W49_ALARM_H
#define W49_ALARM_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*W49AlarmHandler)(void *arg);
typedef struct W49Alarm {
    W49AlarmHandler handler; /* 0x00 */
    void *arg;               /* 0x04 */
    u32 tag;                 /* 0x08 */
    u64 fire;                /* 0x0c */
    struct W49Alarm *prev;   /* 0x14 */
    struct W49Alarm *next;   /* 0x18 */
    u64 period;              /* 0x1c */
    u64 start;               /* 0x24 */
} W49Alarm;

typedef struct {
    u32 f0;            /* 0x00 */
    W49Alarm *head;    /* 0x04 */
    W49Alarm *tail;    /* 0x08 */
} W49AlarmQueue;
extern W49AlarmQueue OSi_UseAlarm;

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_Terminate(void);
u64 OS_GetTick(void);
void OSi_InsertAlarm(W49Alarm *alarm, u64 fire);
void OSi_SetTimer(W49Alarm *alarm);
#ifdef __cplusplus
}
#endif
#endif
