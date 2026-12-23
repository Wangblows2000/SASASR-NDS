#include <nitro/types.h>

#pragma thumb on

void GX_DisableBankForBG(void);
void GX_DisableBankForOBJ(void);
void GX_DisableBankForSubBG(void);
void GX_DisableBankForSubOBJ(void);
void DWCUtilVram_ClearAll(void);
void GX_SetBankForBG(u32);
void GX_SetBankForOBJ(u32);
void GX_SetBankForBGExtPltt(u32);
void GX_SetBankForOBJExtPltt(u32);
void GX_SetBankForTex(u32);
void GX_SetBankForTexPltt(u32);
void GX_SetBankForClearImage(u32);
void GX_SetBankForSubBG(u32);
void GX_SetBankForSubOBJ(u32);
void GX_SetBankForSubBGExtPltt(u32);
void GX_SetBankForSubOBJExtPltt(u32);
void GX_SetBankForLCDC(u32);
extern u32 sSavedBanks_util_vram[];

void DWCUtilVram_Shutdown(void) {
    GX_DisableBankForBG();
    GX_DisableBankForOBJ();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubOBJ();
    DWCUtilVram_ClearAll();
    GX_SetBankForBG(sSavedBanks_util_vram[0]);
    GX_SetBankForOBJ(sSavedBanks_util_vram[1]);
    GX_SetBankForBGExtPltt(sSavedBanks_util_vram[2]);
    GX_SetBankForOBJExtPltt(sSavedBanks_util_vram[3]);
    GX_SetBankForTex(sSavedBanks_util_vram[4]);
    GX_SetBankForTexPltt(sSavedBanks_util_vram[5]);
    GX_SetBankForClearImage(sSavedBanks_util_vram[6]);
    GX_SetBankForSubBG(sSavedBanks_util_vram[7]);
    GX_SetBankForSubOBJ(sSavedBanks_util_vram[8]);
    GX_SetBankForSubBGExtPltt(sSavedBanks_util_vram[9]);
    GX_SetBankForSubOBJExtPltt(sSavedBanks_util_vram[10]);
    GX_SetBankForLCDC(sSavedBanks_util_vram[12]);
    *(vu16 *)0x04000050 = 0;
    *(vu16 *)0x04001050 = 0;
    *(vu32 *)0x04000010 = 0;
    *(vu32 *)0x04000014 = 0;
    *(vu32 *)0x04000018 = 0;
    *(vu32 *)0x0400001c = 0;
    *(vu32 *)0x04001010 = 0;
    *(vu32 *)0x04001014 = 0;
    *(vu32 *)0x04001018 = 0;
    *(vu32 *)0x0400101c = 0;
}

#pragma thumb reset
