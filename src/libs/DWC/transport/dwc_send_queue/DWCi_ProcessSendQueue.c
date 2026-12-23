#include <nitro/types.h>
#include <w33/sendq.h>

#pragma thumb on

typedef s32 (*W33SendCb)(u32, void *, u32, s32);

BOOL DWCi_ProcessSendQueue(W33SendCb cb) {
    W33QNode *n;
    s32 i;
    for (n = sSendQueue_dwc_send_queue.head; n != NULL; n = n->next) {
        for (i = 0; i < 3; i++) {
            if (cb(n->unk0, n->buf, n->size, 1) == 0) {
                sSendQueue_dwc_send_queue.size -= n->size;
                DWC_Free(4, n->buf, n->size);
                n->buf = NULL;
                n->size = 0;
                n->unk0 = 0;
                break;
            }
        }
        if (i == 3) {
            break;
        }
    }
    for (n = sSendQueue_dwc_send_queue.head; n != NULL; n = sSendQueue_dwc_send_queue.head) {
        if (n->buf != NULL) {
            break;
        }
        sSendQueue_dwc_send_queue.head = n->next;
        DWC_Free(4, n, 0);
    }
    return sSendQueue_dwc_send_queue.head == NULL;
}

#pragma thumb reset
