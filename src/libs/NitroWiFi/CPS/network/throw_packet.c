#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u8 *buf;
    u8 pad24[0x38];
    u32 size;
    volatile u32 writePos;
    volatile u32 readPos;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 wfailed;
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

#pragma thumb on

void throw_packet(void) {
    u32 e = OS_DisableInterrupts();

    wfailed.readPos += *(u16 *)(wfailed.buf + wfailed.readPos);
    if (wfailed.readPos >= wfailed.size) {
        wfailed.readPos = 0;
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
