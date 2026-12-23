#ifndef W49_VALARM_H
#define W49_VALARM_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*W49VAlarmHandler)(void *arg);
typedef struct W49VAlarm {
    W49VAlarmHandler handler; /* 0x00 */
    void *arg;                /* 0x04 */
    u32 tag;                  /* 0x08 */
    u32 frame;                /* 0x0c */
    s16 fire;                 /* 0x10 */
    s16 delay;                /* 0x12 */
    struct W49VAlarm *prev;   /* 0x14 */
    struct W49VAlarm *next;   /* 0x18 */
    BOOL period;              /* 0x1c */
    s16 finish;               /* 0x20 */
    s16 pad22;
    BOOL canceled;            /* 0x24 */
} W49VAlarm;

typedef struct {
    u32 f0;              /* 0x00 */
    s32 prevVCount;      /* 0x04 */
    u32 frameCount;      /* 0x08 */
    W49VAlarm *head;     /* 0x0c */
    W49VAlarm *tail;     /* 0x10 */
} W49VAlarmQueue;
extern W49VAlarmQueue OSi_UseVAlarm;

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_Terminate(void);
#ifdef __cplusplus
}
#endif
#endif
