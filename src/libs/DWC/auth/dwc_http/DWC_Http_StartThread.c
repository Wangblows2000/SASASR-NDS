#include <nitro/types.h>

#pragma thumb on

extern u32 sIsTestServer_dwc_http;
void OS_InitMutex(void *p);
BOOL OS_IsThreadTerminated(void *p);
void OS_CreateThread(void *t, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void OS_WakeupThreadDirect(void *t);
void DWCi_Http_Thread(void *arg);

void DWC_Http_StartThread(u8 *o, u32 prio) {
    *(u32 *)(o + 0x1c4c) = 0;
    OS_InitMutex(o + 0x1c34);
    OS_InitMutex(o + 0x1a54);
    if (*(u32 *)(o + 0x1018) == 1) {
        sIsTestServer_dwc_http = 1;
    } else {
        sIsTestServer_dwc_http = 0;
    }
    if (*(u32 *)(o + 0x1be0) == 0 || OS_IsThreadTerminated(o + 0x1b74)) {
        OS_CreateThread(o + 0x1b74, DWCi_Http_Thread, o, o + 0x1000, 0x1000, prio);
        OS_WakeupThreadDirect(o + 0x1b74);
    }
}

#pragma thumb reset
