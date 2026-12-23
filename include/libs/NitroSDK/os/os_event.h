#ifndef LIBS_NITROSDK_OS_OS_EVENT_H
#define LIBS_NITROSDK_OS_OS_EVENT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct CARDLockWait CARDLockWait;
typedef struct OSEvent OSEvent;
typedef struct OSThreadQueue OSThreadQueue;

struct OSEvent {
    /* 000 */ u32 flag;
    /* 004 */ OSThreadQueue queue;  /* threads in OS_WaitEventEx */
};

struct CARDLockWait {
    /* 000 */ OSEvent event;  /* {flag, queue} */
    /* 00c */ OSVAlarm alarm;  /* 28h bytes */
    /* 034 */ BOOL (*condition)(void *arg);
    /* 038 */ void *arg;
};

#ifdef __cplusplus
extern "C" {
#endif

void OS_InitEvent(u8 *p0);
u32 OS_WaitEventEx(CARDLockWait *ev, u32 pattern, s32 mode, u32 clearBits);
void OS_SignalEvent(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_EVENT_H */
