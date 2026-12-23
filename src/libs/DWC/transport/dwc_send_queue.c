#include <nitro/types.h>
#include "libs/DWC/transport/dwc_send_queue.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/GameSpy/gt2/gt2Main.h"

#pragma thumb on

void DWCi_InitSendQueue(void) {
    *(u32 *)((u8 *)&sSendQueue_dwc_send_queue) = 0;
    *(u32 *)((u8 *)((u8 *)&sSendQueue_dwc_send_queue) + 0x4) = 0;
}

void DWCi_FreeSendQueue(void) {
    DWCSendQueueNode *n;
    while ((n = sSendQueue_dwc_send_queue.head) != NULL) {
        sSendQueue_dwc_send_queue.head = n->next;
        ((void (*)(s32, void *, u32))DWC_Free)(4, n->data, n->size);
        ((void (*)(s32, void *, u32))DWC_Free)(4, n, 0);
    }
    sSendQueue_dwc_send_queue.head = NULL;
    sSendQueue_dwc_send_queue.size = 0;
}

BOOL DWCi_IsSendQueueWritable(void) {
    if (sSendQueue_dwc_send_queue.size < 0x6000) {
        return TRUE;
    }
    return FALSE;
}

void DWCi_FlushSendQueue(void) {
    DWCi_ProcessSendQueue((W33SendCb)(u32)gt2Send);
}

BOOL DWCi_ProcessSendQueue(W33SendCb cb) {
    DWCSendQueueNode *n;
    s32 i;
    for (n = sSendQueue_dwc_send_queue.head; n != NULL; n = n->next) {
        for (i = 0; i < 3; i++) {
            if (cb((u32)n->connection, n->data, n->size, 1) == 0) {
                sSendQueue_dwc_send_queue.size -= n->size;
                ((void (*)(s32, void *, u32))DWC_Free)(4, n->data, n->size);
                n->data = NULL;
                n->size = 0;
                n->connection = 0;
                break;
            }
        }
        if (i == 3) {
            break;
        }
    }
    for (n = sSendQueue_dwc_send_queue.head; n != NULL; n = sSendQueue_dwc_send_queue.head) {
        if (n->data != NULL) {
            break;
        }
        sSendQueue_dwc_send_queue.head = n->next;
        ((void (*)(s32, void *, u32))DWC_Free)(4, n, 0);
    }
    return sSendQueue_dwc_send_queue.head == NULL;
}

#pragma thumb reset

