#ifndef LIBS_DWC_TRANSPORT_DWC_SEND_QUEUE_H
#define LIBS_DWC_TRANSPORT_DWC_SEND_QUEUE_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCSendQueue DWCSendQueue;
typedef struct DWCSendQueueNode DWCSendQueueNode;

struct DWCSendQueue {
    /* 000 */ DWCSendQueueNode *head;
    /* 004 */ s32 size;  /* bytes waiting; push fails above 8000h, DWC_IsSendableReliable needs < 6000h */
};

struct DWCSendQueueNode {
    /* 000 */ void *connection;  /* GT2Connection */
    /* 004 */ void *data;
    /* 008 */ u32 size;
    /* 00c */ struct DWCSendQueueNode *next;
};

typedef s32 (*W33SendCb)(u32, void *, u32, s32);

#ifdef __cplusplus
extern "C" {
#endif

extern DWCSendQueue sSendQueue_dwc_send_queue;

void DWCi_InitSendQueue(void);
void DWCi_FreeSendQueue(void);
BOOL DWCi_IsSendQueueWritable(void);
void DWCi_FlushSendQueue(void);
BOOL DWCi_ProcessSendQueue(W33SendCb cb);
BOOL DWCi_PushSendQueue(u32 a, const void *src, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_TRANSPORT_DWC_SEND_QUEUE_H */
