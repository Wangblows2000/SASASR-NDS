#ifndef W49_MUTEX_H
#define W49_MUTEX_H
#include "w49/thread.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Same layout as W49Mutex, with the count/type word accessed raw. */
typedef struct {
    W49ThreadQueue queue;   /* 0x00 */
    W49Thread *thread;      /* 0x08 */
    u32 state;              /* 0x0c: count in bits 0-23, type in 24-31 */
} W49MutexRaw;

#define W49_MUTEX_TYPE(m)  ((m)->state & 0xff000000)
#define W49_MUTEX_COUNT(m) ((m)->state & 0x00ffffff)
#define W49_MUTEX_SET_COUNT(m, c) ((m)->state = W49_MUTEX_TYPE(m) | ((c) & 0x00ffffff))

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_WakeupThread(W49ThreadQueue *queue);
#ifdef __cplusplus
}
#endif
#endif
