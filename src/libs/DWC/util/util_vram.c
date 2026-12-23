#include <nitro/types.h>
#include "libs/DWC/util/util_vram.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_021203d0 UnkStruct_021203d0;

struct UnkStruct_021203d0 {
    void *f[13];
};

#pragma thumb on

void DWCUtilVram_Init(void) {
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[0] = ((void * (*)(void))GX_DisableBankForBG)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[1] = ((void * (*)(void))GX_DisableBankForOBJ)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[2] = ((void * (*)(void))GX_DisableBankForBGExtPltt)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[3] = ((void * (*)(void))GX_DisableBankForOBJExtPltt)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[4] = ((void * (*)(void))GX_DisableBankForTex)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[5] = ((void * (*)(void))GX_DisableBankForTexPltt)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[6] = ((void * (*)(void))GX_DisableBankForClearImage)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[7] = ((void * (*)(void))GX_DisableBankForSubBG)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[8] = ((void * (*)(void))GX_DisableBankForSubOBJ)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[9] = ((void * (*)(void))GX_DisableBankForSubBGExtPltt)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[10] = ((void * (*)(void))GX_DisableBankForSubOBJExtPltt)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[11] = ((void * (*)(void))GX_DisableBankForARM7)();
    (*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[12] = ((void * (*)(void))GX_DisableBankForLCDC)();
    ((void (*)(void *))GX_SetBankForARM7)((*(UnkStruct_021203d0 *)sSavedBanks_util_vram).f[11]);
    DWCUtilVram_ClearAll();
}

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

void DWCUtilVram_ClearAll(void) {
    GX_SetBankForLCDC(0x1f3);
    MIi_CpuClearFast(0, (void *)0x06800000, 0x40000);
    MIi_CpuClearFast(0, (void *)0x06880000, 0x24000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0x200, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0x200, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
}

#pragma thumb reset

