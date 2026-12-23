#ifndef LIBS_NITROSDK_OS_OS_ALARM_H
#define LIBS_NITROSDK_OS_OS_ALARM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct OSAlarm OSAlarm;
typedef struct OSiAlarm OSiAlarm;
typedef struct UnkAlarm_020d7ef8 UnkAlarm_020d7ef8;

typedef u64 OSTick;

struct OSiAlarm {
    /* 000 */ OSAlarmHandler handler;  /* 0 = not in use */
    /* 004 */ void *arg;
    /* 008 */ u32 tag;  /* cleared by OS_CreateAlarm */
    /* 00c */ OSTick fire;
    /* 014 */ OSAlarm *prev;
    /* 018 */ OSAlarm *next;
    /* 01c */ OSTick period;  /* 0 = one shot */
    /* 024 */ OSTick start;  /* of a periodic alarm */
};

typedef void (*W49AlarmHandler)(void *arg);

struct UnkAlarm_020d7ef8 {
    u8 _0[0xc];
    u64 fire;                         /* 0x0c */
    struct UnkAlarm_020d7ef8 *prev;   /* 0x14 */
    struct UnkAlarm_020d7ef8 *next;   /* 0x18 */
    u64 period;                       /* 0x1c */
    u64 start;                        /* 0x24 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 OSi_UseAlarm[];

void OSi_SetTimer(OSiAlarm *alarm);
void OS_InitAlarm(void);
s32 OS_IsAlarmAvailable(void);
void OS_CreateAlarm(u8 *p0);
void OSi_InsertAlarm(UnkAlarm_020d7ef8 *a, u64 fire);
void OS_SetAlarm(OSiAlarm *alarm, u64 tick, W49AlarmHandler handler, void *arg);
void OS_SetPeriodicAlarm(OSiAlarm *alarm, u64 start, u64 period, W49AlarmHandler handler, void *arg);
void OS_CancelAlarm(u8 *p0);
void OSi_AlarmHandler(void);
void OSi_ArrangeTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_ALARM_H */
