#include <nitro/types.h>

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);

typedef struct {
    u8 pad[0x388];
    u32 ready[2];
} UnkStruct_02fffc00;

extern u16 FifoCtrlInit;
extern PxiCb FifoRecvCallbackTable[32];
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
void OS_ResetRequestIrqMask(u32 mask);
void OS_SetIrqFunction(u32 mask, void (*fn)(void));
void OS_EnableIrqMask(u32 mask);
void PXIi_HandlerRecvFifoNotEmpty(void);

static inline s32 GetRemote(void) { return *(vu16 *)0x04000180 & 0xf; }

#pragma thumb on
void PXI_InitFifo(void) {
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    u32 e = OS_DisableInterrupts();
    if (FifoCtrlInit == 0) {
        s32 i;
        FifoCtrlInit = 1;
        w->ready[0] = 0;
        for (i = 0; i < 32; i++) {
            FifoRecvCallbackTable[i] = 0;
        }
        *(vu16 *)0x04000184 = 0xc408;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        for (i = 0; ; i++) {
            s32 remote = GetRemote();
            s32 timeout;
            *(vu16 *)0x04000180 = remote << 8;
            if (remote == 0 && i > 4) {
                break;
            }
            for (timeout = 1000; (*(vu16 *)0x04000180 & 0xf) == remote; timeout--) {
                if (timeout <= 0) {
                    i = 0;
                    break;
                }
            }
        }
    }
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
