#ifndef W33_SENDQ_H
#define W33_SENDQ_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W33QNode {
    u32 unk0;
    void *buf;                 /* 0x04 */
    u32 size;                  /* 0x08 */
    struct W33QNode *next;     /* 0x0c */
} W33QNode;

typedef struct W33Queue {
    W33QNode *head;
    u32 size;
} W33Queue;

extern W33Queue sSendQueue_dwc_send_queue;

void *DWC_Alloc(s32 heap, u32 size);
void DWC_Free(s32 heap, void *p, u32 size);

#ifdef __cplusplus
}
#endif
#endif
