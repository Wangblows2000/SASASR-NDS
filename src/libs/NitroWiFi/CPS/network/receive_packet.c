#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u8 *buf;
    u8 pad24[0x30];
    void *volatile thread;
    u8 pad58[4];
    u32 size;
    volatile u32 writePos;
    volatile u32 readPos;
} UnkStruct_02121dd8;

typedef struct {
    u8 pad[4];
    void *current;
} UnkStruct_02129724;

extern UnkStruct_02121dd8 wfailed;
extern UnkStruct_02129724 OSi_ThreadInfo;
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void OS_SleepThread(void *queue);

#pragma thumb on

u8 *receive_packet(u32 *outLen) {
    u32 e;
    u16 len;
    u8 *buf;

    e = OS_DisableInterrupts();
    while (wfailed.readPos == wfailed.writePos) {
        void *volatile cur = OSi_ThreadInfo.current;
        wfailed.thread = cur;
        OS_SleepThread(NULL);
        wfailed.thread = NULL;
    }
    OS_RestoreInterrupts(e);
    buf = wfailed.buf;
    do {
        if (wfailed.size - wfailed.readPos < 2) {
            wfailed.readPos = 0;
        }
        len = *(u16 *)(buf + wfailed.readPos);
        if (len == 0) {
            wfailed.readPos = 0;
        }
    } while (len == 0);
    *outLen = len - 2;
    return wfailed.buf + wfailed.readPos + 2;
}

#pragma thumb reset
