#include <nitro/types.h>

typedef struct {
    u8 *buf0;
    u8 *buf1;
    u32 f8;
    u8 *buf2;
    u8 *buf3;
    u16 dma;
    u8 pad16[0xcc - 0x16];
    u32 tabA[16];
    u32 tabB[16];
    u32 f14c;
    u16 f150;
} UnkWork_020ddf6c;

typedef struct {
    vu16 initialized;
    u16 pad2;
    UnkWork_020ddf6c *work;
} UnkState_020ddf6c;

extern UnkState_020ddf6c sSystem_wm_system;
extern u8 sCommandQueue_wm_system[];
extern u8 sCommandMessages_wm_system[];
typedef struct {
    u16 f0;
    u8 pad2[0xfe];
} UnkMsg_020ddf6c;

extern UnkMsg_020ddf6c sCommandBuffers_wm_system[];

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
BOOL OS_IsOnVram(void *p);
void PXI_Init(void);
BOOL PXI_IsCallbackReady(u32 tag, u32 flag);
void DC_InvalidateRange(void *p, u32 size);
void MIi_DmaFill32(u32 dma, void *dst, u32 val, u32 size, BOOL flag);
void WmClearFifoRecvFlag(void);
void OS_InitMessageQueue(void *queue, void *msgs, s32 n);
void DC_StoreRange(void *p, u32 size);
s32 OS_SendMessage(void *queue, void *msg, s32 flags);
void PXI_SetFifoRecvCallback(u32 tag, void (*cb)(void));
void WmReceiveFifo(void);

#pragma thumb on
#pragma opt_rotateloops off
#pragma opt_common_subs off
s32 WmInitCore(void *buf, u16 dma, u32 size)
{
    u32 e;
    int i;

    e = OS_DisableInterrupts();
    if (sSystem_wm_system.initialized != 0) {
        OS_RestoreInterrupts(e);
        return 3;
    }
    if (buf == NULL) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    if (OS_IsOnVram(buf)) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    if (dma > 3) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    if ((u32)buf & 0x1f) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    PXI_Init();
    if (!PXI_IsCallbackReady(10, 1)) {
        OS_RestoreInterrupts(e);
        return 4;
    }
    DC_InvalidateRange(buf, size);
    MIi_DmaFill32(dma, buf, 0, size, 1);
    sSystem_wm_system.work = (UnkWork_020ddf6c *)buf;
    ((UnkWork_020ddf6c *)buf)->buf0 = (u8 *)buf + 0x200;
    sSystem_wm_system.work->buf1 = sSystem_wm_system.work->buf0 + 0x300;
    sSystem_wm_system.work->buf2 = sSystem_wm_system.work->buf1 + 0x800;
    sSystem_wm_system.work->buf3 = sSystem_wm_system.work->buf2 + 0x100;
    WmClearFifoRecvFlag();
    sSystem_wm_system.work->dma = dma;
    sSystem_wm_system.work->f14c = 0;
    sSystem_wm_system.work->f150 = 0;
    for (i = 0; i < 16; i++) {
        sSystem_wm_system.work->tabA[i] = 0;
        sSystem_wm_system.work->tabB[i] = 0;
    }
    OS_InitMessageQueue(sCommandQueue_wm_system, sCommandMessages_wm_system, 10);
    for (i = 0; i < 10; i++) {
        sCommandBuffers_wm_system[i].f0 = 0x8000;
        DC_StoreRange(&sCommandBuffers_wm_system[i], 2);
        OS_SendMessage(sCommandQueue_wm_system, &sCommandBuffers_wm_system[i], 1);
    }
    PXI_SetFifoRecvCallback(10, WmReceiveFifo);
    sSystem_wm_system.initialized = 1;
    OS_RestoreInterrupts(e);
    return 0;
}
#pragma thumb reset
