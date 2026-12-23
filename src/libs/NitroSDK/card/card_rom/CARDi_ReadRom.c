#include <nitro/types.h>
#include <w71/card.h>

#pragma thumb on

extern W71Card cardi_common;
extern W71Rom sRomStat_card_rom;
extern u32 sCachedPageOffset_card_rom[];
extern u8 data_02128f90[];

void CARD_CheckEnabled(void);
u32 CARDi_GetAccessLevel(void);
void OS_Terminate(void);
BOOL CARDi_WaitTask(W71Card *c, BOOL set, void (*cb)(void *), void *arg);
void *CARDi_GetDmaInterface(u32 dma);
void CARDi_ReadEnd(void);
void CARDi_ReadRomWithCPU(void);
void CARDi_ReadRomSyncCore(W71Card *c);
BOOL CARDi_IsRomDmaAvailable(u32 dma, u32 src, u32 dst, u32 len);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void CARDi_InvalidateICache(u32 a, u32 b, u32 c);
void CARDi_InvalidateDCache(u32 a, u32 b, u32 c);
void CARDi_ReadRomWithDMA(void *p);
void CARD_WaitRomAsync(void);
BOOL CARDi_ExecuteTask(void (*task)(W71Card *), BOOL async);

void CARDi_ReadRom(u32 dma, u32 src, u32 dst, u32 len, void (*cb)(void *), void *arg, BOOL async) {
    W71Card *c = &cardi_common;
    CARD_CheckEnabled();
    if (!(CARDi_GetAccessLevel() & 4)) {
        OS_Terminate();
    }
    CARDi_WaitTask(c, TRUE, cb, arg);
    c->dmaIf = (W71DmaIf *)CARDi_GetDmaInterface(dma);
    c->dma = c->dmaIf ? (s32)(dma & 3) : -1;
    if ((u32)c->dma <= 3) {
        c->dmaIf->stop(c->dma);
    }
    src += sRomStat_card_rom.base;
    c->src = src;
    c->dst = dst;
    c->len = len;
    sRomStat_card_rom.f14 = (void *)CARDi_ReadEnd;
    sRomStat_card_rom.f18 = 0;
    sRomStat_card_rom.f1c = src;
    sRomStat_card_rom.f20 = dst;
    sRomStat_card_rom.f24 = len;
    sRomStat_card_rom.f28 = 0;
    if (sRomStat_card_rom.readFunc == (void *)CARDi_ReadRomWithCPU && CARDi_IsRomDmaAvailable(c->dma, dst, src, len)) {
        u32 en = OS_DisableInterrupts();
        if (sRomStat_card_rom.f4) {
            CARDi_InvalidateICache(c->dst, c->len, c->fc);
        }
        if (sCachedPageOffset_card_rom[1]) {
            CARDi_InvalidateDCache(c->dst, c->len, c->f10);
        }
        OS_RestoreInterrupts(en);
        CARDi_ReadRomWithDMA(data_02128f90);
        if (!async) {
            CARD_WaitRomAsync();
        }
    } else {
        if (sRomStat_card_rom.f4) {
            CARDi_InvalidateICache(c->dst, c->len, c->fc);
        }
        CARDi_ExecuteTask(CARDi_ReadRomSyncCore, async);
    }
}

#pragma thumb reset
