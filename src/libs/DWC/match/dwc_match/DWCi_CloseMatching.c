#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u32 unk10;
    u32 unk14;
} UnkStruct_021205fc;

extern UnkStruct_021205fc sMatchState_dwc_match;

void ServerBrowserFree(void *p);
void DWCi_FreeNatNegotiation(void);
void DWCi_SetMatchStatus(s32 a);
void DWC_Free(s32 a, u32 b, s32 c);
void DWCi_ClearGameMatchKeys(void);
void DWCi_NodeInfoList_Clear(void);
void DWCi_ClearNewNodeInfo(void);
void DWCi_SetMatchGPStatus(s32 a);

void DWCi_CloseMatching(void) {
    if (DWCi_GetMatchCnt() == NULL) {
        return;
    }
    if (DWCi_GetMatchCnt()->unk5E0 != NULL) {
        if (sMatchState_dwc_match.unk14 == 0) {
            ServerBrowserFree(DWCi_GetMatchCnt()->unk5E0);
            DWCi_GetMatchCnt()->unk5E0 = NULL;
        } else {
            sMatchState_dwc_match.unk10 = 1;
        }
    }
    DWCi_FreeNatNegotiation();
    DWCi_SetMatchStatus(0);
    if (sMatchState_dwc_match.unkC != 0) {
        DWC_Free(4, sMatchState_dwc_match.unkC, 0);
        sMatchState_dwc_match.unkC = 0;
    }
    DWCi_ClearGameMatchKeys();
    DWCi_GetMatchCnt()->unk4C = 1;
    DWCi_NodeInfoList_Clear();
    DWCi_ClearNewNodeInfo();
    DWCi_GetMatchCnt()->unk7C4 = 1;
    DWCi_SetMatchGPStatus(1);
}

#pragma thumb reset
