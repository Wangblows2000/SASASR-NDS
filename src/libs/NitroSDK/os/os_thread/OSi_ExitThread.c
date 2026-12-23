#include <nitro/types.h>
#include "w49/thread.h"

u32 OS_DisableInterrupts(void);
void OSi_ExitThread_Destroy(void);

#pragma thumb on

void OSi_ExitThread(void *arg) {
    W49Thread *cur = *OSi_SystemCallbackInSwitchThread.currentPtr;
    void (*dtor)(void *) = cur->destructor;
    if (dtor) {
        cur->destructor = 0;
        dtor(arg);
        OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}

#pragma thumb reset
