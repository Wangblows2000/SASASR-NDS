#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

void OS_LockMutex(void *p);
void OS_UnlockMutex(void *p);
BOOL OS_IsThreadTerminated(void *p);
void OS_JoinThread(void *p);
void DWC_Http_Abort(void);

void DWC_Auth_Abort(void) {
    if (W24_CTX == 0) {
        return;
    }
    OS_LockMutex(W24_CTX + 0x13d8);
    W24_U32(W24_CTX, 0x13f0) = 1;
    OS_UnlockMutex(W24_CTX + 0x13d8);
    if (W24_U32(W24_CTX, 0x1314) != 0) {
        DWC_Http_Abort();
    }
    if (W24_U32(W24_CTX, 0x1384) != 0 && !OS_IsThreadTerminated(W24_CTX + 0x1318)) {
        OS_JoinThread(W24_CTX + 0x1318);
    }
}

#pragma thumb reset
