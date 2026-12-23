#include <nitro/types.h>

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);

typedef struct {
    u8 pad[0x388];
    u32 ready[2];
} UnkStruct_02fffc00;

extern PxiCb FifoRecvCallbackTable[32];
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);

#pragma thumb on
void PXI_SetFifoRecvCallback(u32 tag, PxiCb cb) {
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    u32 e = OS_DisableInterrupts();
    FifoRecvCallbackTable[tag] = cb;
    if (cb) {
        w->ready[0] |= 1 << tag;
    } else {
        w->ready[0] &= ~(1 << tag);
    }
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
