#include <nitro/types.h>
#include <w33/sendq.h>

#pragma thumb on

void DWCi_FreeSendQueue(void) {
    W33QNode *n;
    while ((n = sSendQueue_dwc_send_queue.head) != NULL) {
        sSendQueue_dwc_send_queue.head = n->next;
        DWC_Free(4, n->buf, n->size);
        DWC_Free(4, n, 0);
    }
    sSendQueue_dwc_send_queue.head = NULL;
    sSendQueue_dwc_send_queue.size = 0;
}

#pragma thumb reset
