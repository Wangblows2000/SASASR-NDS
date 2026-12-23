#ifndef LIBS_NITROSDK_GX_GX_VRAMCNT_H
#define LIBS_NITROSDK_GX_GX_VRAMCNT_H

#include <nitro/types.h>
#include "base.h"

typedef struct W47_VramBanks W47_VramBanks;

struct W47_VramBanks {
    u16 lock;
    u16 bank[12];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u16 GXi_VRamLockId;
extern u8 gGXState[];
extern u8 data_02129526[];
extern u8 data_02129528[];
extern u8 data_0212952a[];
extern u8 data_0212952c[];
extern u8 data_0212952e[];
extern u8 data_02129530[];
extern u8 data_02129532[];
extern u8 data_02129534[];
extern u8 data_02129536[];
extern u8 data_02129538[];
extern u8 data_0212953a[];
extern u8 data_0212953c[];

void GX_VRAMCNT_SetLCDC_(u32 mask);
void GX_SetBankForBG(int bank);
void GX_SetBankForOBJ(s32 bank);
void GX_SetBankForBGExtPltt(s32 bank);
void GX_SetBankForOBJExtPltt(s32 bank);
void GX_SetBankForTex(int bank);
void GX_SetBankForTexPltt(s32 bank);
void GX_SetBankForClearImage(s32 bank);
void GX_SetBankForARM7(s32 bank);
void GX_SetBankForLCDC(s32 mask);
void GX_SetBankForSubBG(s32 bank);
void GX_SetBankForSubOBJ(s32 bank);
void GX_SetBankForSubBGExtPltt(s32 bank);
void GX_SetBankForSubOBJExtPltt(s32 bank);
s32 resetBankForX_(u8 *p0);
void GX_ResetBankForBG(void);
void GX_ResetBankForOBJ(void);
void GX_ResetBankForBGExtPltt(void);
void GX_ResetBankForOBJExtPltt(void);
void GX_ResetBankForTex(void);
void GX_ResetBankForTexPltt(void);
void GX_ResetBankForSubBG(void);
void GX_ResetBankForSubOBJ(void);
void GX_ResetBankForSubBGExtPltt(void);
void GX_ResetBankForSubOBJExtPltt(void);
u32 disableBankForX_(u16 *p);
void GX_DisableBankForBG(void);
void GX_DisableBankForOBJ(void);
void GX_DisableBankForBGExtPltt(void);
void GX_DisableBankForOBJExtPltt(void);
void GX_DisableBankForTex(void);
void GX_DisableBankForTexPltt(void);
void GX_DisableBankForClearImage(void);
void GX_DisableBankForARM7(void);
void GX_DisableBankForLCDC(void);
void GX_DisableBankForSubBG(void);
void GX_DisableBankForSubOBJ(void);
void GX_DisableBankForSubBGExtPltt(void);
void GX_DisableBankForSubOBJExtPltt(void);
s32 GX_GetBankForBGExtPltt(void);
u32 func_020d00b8(u32 mask);
void GX_GetSizeOfBG(void);
void GX_GetSizeOfOBJ(void);
void GX_GetSizeOfTex(void);
void GX_GetSizeOfTexPltt(void);
void GX_GetSizeOfSubBG(void);
void GX_GetSizeOfSubOBJ(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_VRAMCNT_H */
