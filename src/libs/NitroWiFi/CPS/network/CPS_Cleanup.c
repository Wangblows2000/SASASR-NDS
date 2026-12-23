#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u32 f20;
    u8 pad24[0x30];
    u32 f54;
    u8 pad58[4];
    u32 f5c;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 wfailed;
extern u8 scavenger_thread[];
extern u8 tcpip_thread[];
extern u8 sDelayedAckAlarm_network[];
extern u8 sDelayedAckThread_network[];
void CPS_CalmDown(void);
void OS_JoinThread(void *p);
void OS_DestroyThread(void *p);
void OS_CancelAlarm(void *p);
s32 OS_IsThreadTerminated(void *p);
void OS_WakeupThreadDirect(void *p);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void reset_network_vars(u32 a);

#pragma thumb on

void CPS_Cleanup(void) {
    u32 e;

    CPS_CalmDown();
    OS_JoinThread(scavenger_thread);
    OS_DestroyThread(tcpip_thread);
    OS_CancelAlarm(sDelayedAckAlarm_network);
    e = OS_DisableInterrupts();
    if (OS_IsThreadTerminated(sDelayedAckThread_network) == 0) {
        OS_WakeupThreadDirect(sDelayedAckThread_network);
    }
    OS_RestoreInterrupts(e);
    OS_JoinThread(sDelayedAckThread_network);
    wfailed.f54 = 0;
    reset_network_vars(0);
    wfailed.f20 = 0;
    wfailed.f5c = 0;
}

#pragma thumb reset
