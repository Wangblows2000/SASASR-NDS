#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 pad4[8];
    u32 fc;
    u32 f10;
    u8 *f14;
} UnkStruct_02041420;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);

void NetPacketQueue_Pop(UnkStruct_02041420 *r) {
    u32 len = ((*(u32 *)(r->f14 + r->fc) >> 16) + 3) & ~3;
    u32 e;
    r->fc += len;
    if (r->fc >= r->f0) {
        r->fc -= r->f0;
    }
    e = OS_DisableInterrupts();
    r->f10 -= len;
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
