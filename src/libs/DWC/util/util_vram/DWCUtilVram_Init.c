#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f[13];
} UnkStruct_021203d0;

extern UnkStruct_021203d0 sSavedBanks_util_vram;
extern void *GX_DisableBankForBG(void);
extern void *GX_DisableBankForOBJ(void);
extern void *GX_DisableBankForBGExtPltt(void);
extern void *GX_DisableBankForOBJExtPltt(void);
extern void *GX_DisableBankForTex(void);
extern void *GX_DisableBankForTexPltt(void);
extern void *GX_DisableBankForClearImage(void);
extern void *GX_DisableBankForSubBG(void);
extern void *GX_DisableBankForSubOBJ(void);
extern void *GX_DisableBankForSubBGExtPltt(void);
extern void *GX_DisableBankForSubOBJExtPltt(void);
extern void *GX_DisableBankForARM7(void);
extern void *GX_DisableBankForLCDC(void);
extern void GX_SetBankForARM7(void *p);
extern void DWCUtilVram_ClearAll(void);

void DWCUtilVram_Init(void) {
    sSavedBanks_util_vram.f[0] = GX_DisableBankForBG();
    sSavedBanks_util_vram.f[1] = GX_DisableBankForOBJ();
    sSavedBanks_util_vram.f[2] = GX_DisableBankForBGExtPltt();
    sSavedBanks_util_vram.f[3] = GX_DisableBankForOBJExtPltt();
    sSavedBanks_util_vram.f[4] = GX_DisableBankForTex();
    sSavedBanks_util_vram.f[5] = GX_DisableBankForTexPltt();
    sSavedBanks_util_vram.f[6] = GX_DisableBankForClearImage();
    sSavedBanks_util_vram.f[7] = GX_DisableBankForSubBG();
    sSavedBanks_util_vram.f[8] = GX_DisableBankForSubOBJ();
    sSavedBanks_util_vram.f[9] = GX_DisableBankForSubBGExtPltt();
    sSavedBanks_util_vram.f[10] = GX_DisableBankForSubOBJExtPltt();
    sSavedBanks_util_vram.f[11] = GX_DisableBankForARM7();
    sSavedBanks_util_vram.f[12] = GX_DisableBankForLCDC();
    GX_SetBankForARM7(sSavedBanks_util_vram.f[11]);
    DWCUtilVram_ClearAll();
}

#pragma thumb reset
