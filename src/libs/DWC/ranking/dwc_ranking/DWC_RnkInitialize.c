#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
} UnkStruct_02120414;
typedef struct {
    u8 pad[0x1c];
    u32 unk1C;
} UnkStruct_0208efd8;
BOOL DWCi_IsError(void);
BOOL DWC_CheckUserData(UnkStruct_0208efd8 *);
BOOL DWC_CheckHasProfile(UnkStruct_0208efd8 *);
s32 DWC_Auth_GetServerType(void);
void DWCi_RankingSessionInitialize(BOOL, u32);
extern UnkStruct_02120414 sWork_dwc_ranking;

s32 DWC_RnkInitialize(u32 a0, UnkStruct_0208efd8 *a1) {
    if (DWCi_IsError()) {
        return 1;
    }
    if (sWork_dwc_ranking.state != 0) {
        return 3;
    }
    if (!DWC_CheckUserData(a1) || !DWC_CheckHasProfile(a1)) {
        return 6;
    }
    sWork_dwc_ranking.unk4 = a1->unk1C;
    DWCi_RankingSessionInitialize(DWC_Auth_GetServerType() == 1 ? TRUE : FALSE, a0);
    sWork_dwc_ranking.state = 1;
    return 0;
}

#pragma thumb reset
