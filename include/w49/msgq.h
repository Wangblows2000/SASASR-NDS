#ifndef W49_MSGQ_H
#define W49_MSGQ_H
#include "w49/thread.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    W49ThreadQueue queueSend;    /* 0x00 */
    W49ThreadQueue queueReceive; /* 0x08 */
    void **msgArray;             /* 0x10 */
    s32 msgCount;                /* 0x14 */
    s32 firstIndex;              /* 0x18 */
    s32 usedCount;               /* 0x1c */
} W49MessageQueue;

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d6d2c(W49ThreadQueue *queue);
void func_020d6d60(W49ThreadQueue *queue);
#ifdef __cplusplus
}
#endif
#endif
