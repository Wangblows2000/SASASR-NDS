#ifndef LIBS_NITROSDK_OS_OS_VALARM_H
#define LIBS_NITROSDK_OS_OS_VALARM_H

#include <nitro/types.h>
#include "base.h"

typedef struct OSiVAlarm OSiVAlarm;
typedef struct W49VAlarm W49VAlarm;
typedef struct W49VAlarmQueue_OSi_GetVFrame W49VAlarmQueue_OSi_GetVFrame;
typedef struct OSiVAlarm OSVAlarm;

typedef void (*OSAlarmHandler)(void *arg);

struct OSiVAlarm {
    /* 000 */ OSAlarmHandler handler;  /* 0 = not in use */
    /* 004 */ void *arg;
    /* 008 */ u32 tag;
    /* 00c */ u32 frame;  /* frame count (OSi_GetVFrame) in which it fires */
    /* 010 */ s16 fire;  /* scan line */
    /* 012 */ s16 delay;  /* lines it may be late */
    /* 014 */ OSVAlarm *prev;
    /* 018 */ OSVAlarm *next;
    /* 01c */ BOOL period;  /* TRUE = again in every frame */
    /* 020 */ BOOL finish;  /* cleared by OS_CreateVAlarm with a 32-bit write */
    /* 024 */ BOOL canceled;  /* stops a periodic alarm from its own handler */
};

typedef void (*W49VAlarmHandler)(void *arg);

struct W49VAlarm {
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
};

struct W49VAlarmQueue_OSi_GetVFrame {
    u32 f0;              /* 0x00 */
    s32 prevVCount;      /* 0x04 */
    u32 frameCount;      /* 0x08 */
    W49VAlarm *head;     /* 0x0c */
    W49VAlarm *tail;     /* 0x10 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern W49VAlarmQueue_OSi_GetVFrame OSi_UseVAlarm;

void OS_InitVAlarm(void);
void OSi_InsertVAlarm(OSiVAlarm *alarm);
void OSi_AppendVAlarm(u8 *p0);
void OSi_DetachVAlarm(u8 *p0, s32 p1);
void OS_CreateVAlarm(u8 *p0);
void OS_SetVAlarm(OSiVAlarm *alarm, s16 fire, s16 delay, W49VAlarmHandler handler, void *arg);
void OSi_SetNextVAlarm(s32 p0);
void OSi_VAlarmHandler(void);
s32 OSi_CompareVCount(OSiVAlarm *alarm, u32 frame, s32 vcount);
u32 OSi_GetVFrame(s32 vcount);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_VALARM_H */
