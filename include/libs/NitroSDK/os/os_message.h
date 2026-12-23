#ifndef LIBS_NITROSDK_OS_OS_MESSAGE_H
#define LIBS_NITROSDK_OS_OS_MESSAGE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct OSMessageQueue OSMessageQueue;
typedef struct OSThreadQueue OSThreadQueue;

typedef void *OSMessage;

struct OSMessageQueue {
    /* 000 */ OSThreadQueue queueSend;  /* senders waiting for a free place */
    /* 008 */ OSThreadQueue queueReceive;  /* receivers waiting for a message */
    /* 010 */ OSMessage *msgArray;
    /* 014 */ s32 msgCount;  /* size of the array */
    /* 018 */ s32 firstIndex;
    /* 01c */ s32 usedCount;
};

#ifdef __cplusplus
extern "C" {
#endif

void OS_InitMessageQueue(u8 *p0, s32 p1, s32 p2);
BOOL OS_SendMessage(OSMessageQueue *mq, void *msg, s32 flags);
BOOL OS_ReceiveMessage(OSMessageQueue *mq, void **msg, s32 flags);
BOOL OS_JamMessage(OSMessageQueue *mq, void *msg, s32 flags);
BOOL OS_ReadMessage(OSMessageQueue *mq, void **msg, s32 flags);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_MESSAGE_H */
