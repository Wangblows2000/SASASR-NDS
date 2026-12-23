#ifndef LIBS_NITROSDK_SND_SND_ALARM_H
#define LIBS_NITROSDK_SND_SND_ALARM_H

#include <nitro/types.h>
#include "base.h"

typedef struct SNDAlarmCallbackInfo SNDAlarmCallbackInfo;

#define SND_ALARM_NUM              8

typedef void (*SNDAlarmHandler)(void *arg);

struct SNDAlarmCallbackInfo {
    /* 000 */ SNDAlarmHandler func;
    /* 004 */ void *arg;
    /* 008 */ u8 id;  /* raised at each setup and stop, so that late messages are dropped */
    /* 009 */ u8 pad_9[3];
};

#ifdef __cplusplus
extern "C" {
#endif

extern SNDAlarmCallbackInfo sCallbackTable_snd_alarm[8];

void SND_AlarmInit(void);
void SNDi_IncAlarmId(s32 p0);
u8 SNDi_SetAlarmHandler(s32 idx, u32 a, u32 b);
void SNDi_CallAlarmHandler(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SND_SND_ALARM_H */
