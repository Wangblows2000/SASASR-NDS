// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *(*alloc)(u32 size);
    u32 f4;
    void *buf;
    void (*free)(void *p);
} UnkStruct_0211eb40;

extern UnkStruct_0211eb40 sAossDriver;
extern u8 sAossMessageQueue[];
extern u8 sAossMessages[];

void OS_InitMessageQueue(void *mq, void *msgs, s32 n);
BOOL OS_ReceiveMessage(void *mq, void *msg, s32 flags);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
BOOL AOSS_WcmStartup(void (*cb)(void), void *buf, u32 size);
void AOSS_OnWcmMessage(void);

s32 AOSS_Init(void *(*alloc)(u32 size), void (*freefn)(void *p)) {
    s32 more = 1;
    u32 msg;
    u32 e;
    OS_InitMessageQueue(sAossMessageQueue, sAossMessages, 4);
    if (alloc == NULL || freefn == NULL) {
        return -1;
    }
    e = OS_DisableInterrupts();
    sAossDriver.alloc = alloc;
    sAossDriver.free = freefn;
    OS_RestoreInterrupts(e);
    sAossDriver.buf = sAossDriver.alloc(0x5890);
    if (sAossDriver.buf == NULL) {
        return -1;
    }
    if (AOSS_WcmStartup(AOSS_OnWcmMessage, sAossDriver.buf, 0x5890) == 0) {
        more = 0;
    }
    while (more != 0) {
        OS_ReceiveMessage(sAossMessageQueue, &msg, 1);
        switch (msg) {
        case 4:
        case 5:
            break;
        case 6:
            return 0;
        case 0: case 1: case 2: case 3:
        case 7: case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15:
        default:
            more = 0;
            break;
        }
    }
    sAossDriver.free(sAossDriver.buf);
    return -1;
}

#pragma thumb reset
