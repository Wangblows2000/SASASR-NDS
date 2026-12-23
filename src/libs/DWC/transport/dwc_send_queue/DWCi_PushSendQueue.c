// bss: 0x02120d54-0x02120d5c
#include <nitro/types.h>
#define sSendQueue_dwc_send_queue data_02120d54_decl
#include <w33/sendq.h>
#undef sSendQueue_dwc_send_queue

#pragma thumb on

void MIi_CpuCopy32(const void *src, void *dst, u32 size);
W33Queue sSendQueue_dwc_send_queue = {0};

BOOL DWCi_PushSendQueue(u32 a, const void *src, u32 size) {
    W33QNode **pp = &sSendQueue_dwc_send_queue.head;
    W33QNode *n;
    if ((s32)(sSendQueue_dwc_send_queue.size + size) > 0x8000) {
        return FALSE;
    }
    for (n = sSendQueue_dwc_send_queue.head; n != NULL; n = n->next) {
        pp = &n->next;
    }
    *pp = DWC_Alloc(4, sizeof(W33QNode));
    if (*pp == NULL) {
        return FALSE;
    }
    (*pp)->buf = DWC_Alloc(4, size);
    if ((*pp)->buf == NULL) {
        DWC_Free(4, *pp, sizeof(W33QNode));
        *pp = NULL;
        return FALSE;
    }
    (*pp)->unk0 = a;
    (*pp)->size = size;
    (*pp)->next = NULL;
    MIi_CpuCopy32(src, (*pp)->buf, size);
    sSendQueue_dwc_send_queue.size += size;
    return TRUE;
}

#pragma thumb reset
