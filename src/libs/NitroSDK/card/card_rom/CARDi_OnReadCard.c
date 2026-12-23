#include <nitro/types.h>
#include <w46/cardrom.h>

#pragma thumb on

void CARDi_SetRomOpReadPage1(u32 src);
void OS_DisableIrqMask(u32 mask);
void OS_ResetRequestIrqMask(u32 mask);
u32 CARDi_ReadRomIDCore(void);
void CARDi_CheckPulledOutCore(void);

void CARDi_OnReadCard(void) {
    UnkRomReq_020ca17c *req = sRomStat_card_rom.req;
    if (req != 0) {
        req->src += 0x200;
        req->dst += 0x200;
        if ((req->len -= 0x200) != 0) {
            CARDi_SetRomOpReadPage1(req->src);
            return;
        }
        data_02128e40.dma->stop(data_02128e40.dmaCh);
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        sRomStat_card_rom.req = 0;
        CARDi_ReadRomIDCore();
        CARDi_CheckPulledOutCore();
        if (req->cb != 0) {
            req->cb(req->arg);
        }
    }
}

#pragma thumb reset
