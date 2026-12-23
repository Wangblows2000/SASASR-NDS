// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    void (*fc)(u32 arg);
} UnkStruct_0211eb40;

extern UnkStruct_0211eb40 sAossDriver;
extern u8 sAossMessageQueue[];

BOOL AOSS_WcmCleanup(void);
BOOL OS_ReceiveMessage(void *mq, void *msg, s32 flags);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

s32 AOSS_Shutdown(void) {
    s32 more = 1;
    s32 ret = -1;
    u32 msg;
    u32 e;
    if (sAossDriver.fc == NULL) {
        return ret;
    }
    if (AOSS_WcmCleanup() == 0) {
        return -1;
    }
    do {
        OS_ReceiveMessage(sAossMessageQueue, &msg, 1);
        switch (msg) {
        case 4:
        case 5:
            break;
        case 20:
            more = 0;
            ret = 0;
            sAossDriver.fc(sAossDriver.f8);
            break;
        case 0: case 1: case 2: case 3:
        case 6: case 7: case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        default:
            more = 0;
            break;
        }
    } while (more != 0);
    e = OS_DisableInterrupts();
    sAossDriver.f0 = 0;
    sAossDriver.fc = NULL;
    OS_RestoreInterrupts(e);
    return ret;
}

#pragma thumb reset
