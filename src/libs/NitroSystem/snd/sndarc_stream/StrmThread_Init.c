#include <nitro/types.h>

#pragma thumb on

void OS_CreateThread(void *thread, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void StrmThread_Proc(void *arg);
void NNS_FndInitList(void *list, u32 ofs);
void OS_InitMutex(void *m);
void OS_WakeupThreadDirect(void *thread);

void StrmThread_Init(u8 *o, u32 prio) {
    OS_CreateThread(o, StrmThread_Proc, o, o + 0x10c0, 0x1000, prio);
    NNS_FndInitList(o + 0x10e0, 0);
    OS_InitMutex(o + 0x10c8);
    *(u32 *)(o + 0x10c4) = 0;
    *(u32 *)(o + 0x10c0) = 0;
    OS_WakeupThreadDirect(o);
}

#pragma thumb reset
