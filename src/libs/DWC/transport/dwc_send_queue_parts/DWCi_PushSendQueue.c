// bss: 0x02120d54-0x02120d5c
#include <nitro/types.h>
#include "libs/DWC/transport/dwc_send_queue.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#define sSendQueue_dwc_send_queue data_02120d54_decl

#undef sSendQueue_dwc_send_queue

#pragma thumb on

DWCSendQueue sSendQueue_dwc_send_queue = {0};

BOOL DWCi_PushSendQueue(u32 a, const void *src, u32 size) {
    DWCSendQueueNode **pp = &sSendQueue_dwc_send_queue.head;
    DWCSendQueueNode *n;
    if ((s32)(sSendQueue_dwc_send_queue.size + size) > 0x8000) {
        return FALSE;
    }
    for (n = sSendQueue_dwc_send_queue.head; n != NULL; n = n->next) {
        pp = &n->next;
    }
    *pp = ((void * (*)(s32, u32))DWC_Alloc)(4, sizeof(DWCSendQueueNode));
    if (*pp == NULL) {
        return FALSE;
    }
    (*pp)->data = ((void * (*)(s32, u32))DWC_Alloc)(4, size);
    if ((*pp)->data == NULL) {
        ((void (*)(s32, void *, u32))DWC_Free)(4, *pp, sizeof(DWCSendQueueNode));
        *pp = NULL;
        return FALSE;
    }
    (*pp)->connection = (void *)a;
    (*pp)->size = size;
    (*pp)->next = NULL;
    MIi_CpuCopy32(src, (*pp)->data, size);
    sSendQueue_dwc_send_queue.size += size;
    return TRUE;
}

#pragma thumb reset
