#include <nitro/types.h>
#include "w49/thread.h"

typedef struct { u32 flag; W49ThreadQueue queue; } UnkStruct_020d8734;

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_SleepThread(W49ThreadQueue *queue);

#pragma thumb on

u32 OS_WaitEventEx(UnkStruct_020d8734 *ev, u32 pattern, s32 mode, u32 clearBits) {
    u32 result = 0;
    u32 enabled = OS_DisableInterrupts();
    switch (mode) {
    case 0:
        while ((ev->flag & pattern) != pattern) {
            OS_SleepThread(&ev->queue);
        }
        result = *(volatile u32 *)&ev->flag;
        break;
    case 1:
        while (!(ev->flag & pattern)) {
            OS_SleepThread(&ev->queue);
        }
        result = *(volatile u32 *)&ev->flag;
        break;
    }
    if (result) {
        ev->flag &= ~clearBits;
    }
    OS_RestoreInterrupts(enabled);
    return result;
}

#pragma thumb reset
