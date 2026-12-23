#include <nitro/types.h>
#include "w49/thread.h"

typedef struct { u8 data[0x2c]; } UnkStruct_020d6ec8;

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_CreateAlarm(UnkStruct_020d6ec8 *alarm);
void OS_SetAlarm(UnkStruct_020d6ec8 *alarm, u64 tick, void (*handler)(void *), void *arg);
void OSi_SleepAlarmCallback(void *arg);
void OS_SleepThread(W49ThreadQueue *queue);

#pragma thumb on

void OS_Sleep(u32 msec) {
    UnkStruct_020d6ec8 alarm;
    W49Thread *cur;
    u32 enabled;
    OS_CreateAlarm(&alarm);
    cur = *OSi_SystemCallbackInSwitchThread.currentPtr;
    enabled = OS_DisableInterrupts();
    cur->alarmForSleep = &alarm;
    OS_SetAlarm(&alarm, ((u64)msec * 0x82eaULL) / 64, OSi_SleepAlarmCallback, &cur);
    while (cur != 0) {
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
