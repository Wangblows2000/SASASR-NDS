#include <nitro/types.h>
#include <w46/cardrom.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void CARDi_SetRomOpReadPage1(u32 src);
void OS_SetIrqFunction(u32 mask, void (*fn)(void));
void OS_ResetRequestIrqMask(u32 mask);
void OS_EnableIrqMask(u32 mask);
void CARDi_OnReadCard(void);

void CARDi_ReadRomWithDMA(UnkRomReq_020ca17c *req) {
    u32 en = OS_DisableInterrupts();
    sRomStat_card_rom.req = req;
    OS_SetIrqFunction(0x80000, CARDi_OnReadCard);
    OS_ResetRequestIrqMask(0x80000);
    OS_EnableIrqMask(0x80000);
    OS_RestoreInterrupts(en);
    data_02128e40.dma->copy(data_02128e40.dmaCh, 0x04100010, req->dst, 0x200);
    CARDi_SetRomOpReadPage1(req->src);
}

#pragma thumb reset
