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

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_SleepThread(W49ThreadQueue *queue);
void OS_WakeupThread(W49ThreadQueue *queue);
#ifdef __cplusplus
}
#endif
#endif
