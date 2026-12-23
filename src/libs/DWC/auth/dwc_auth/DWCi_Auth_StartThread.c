#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

extern u8 data_0211bf88[];
void OS_InitMutex(void *p);
BOOL OS_IsThreadTerminated(void *p);
void OS_CreateThread(void *t, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void OS_WakeupThreadDirect(void *t);
void DWCi_Auth_Thread(void *arg);

void DWCi_Auth_StartThread(void) {
    OS_InitMutex(W24_CTX + 0x13d8);
    W24_U32(W24_CTX, 0x13f0) = 0;
    if (W24_U32(W24_CTX, 0x1384) == 0 || OS_IsThreadTerminated(W24_CTX + 0x1318)) {
        u8 *c = W24_CTX;
        OS_CreateThread(c + 0x1318, DWCi_Auth_Thread, data_0211bf88, c + 0x1000, 0x1000, 0x10);
        OS_WakeupThreadDirect(W24_CTX + 0x1318);
    }
}

#pragma thumb reset
