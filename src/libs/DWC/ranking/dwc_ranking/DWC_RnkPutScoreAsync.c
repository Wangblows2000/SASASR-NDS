#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
} UnkStruct_02120414;
BOOL DWCi_IsError(void);
s32 DWCi_RankingSessionPutAsync(u32, u32, u32, u32, u32, u32);
BOOL DWCi_RnkCheckTimeout(s32);
extern UnkStruct_02120414 sWork_dwc_ranking;

s32 DWC_RnkPutScoreAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (DWCi_IsError()) {
        return 1;
    }
    if (sWork_dwc_ranking.state != 1 && sWork_dwc_ranking.state != 4) {
        return 7;
    }
    if (a0 > 1000 || a4 > 764) {
        return 2;
    }
    if (a3 == 0 && a4 != 0) {
        return 2;
    }
    switch (DWCi_RankingSessionPutAsync(a0, sWork_dwc_ranking.unk4, a1, a2, a3, a4)) {
    case 3:
        return 8;
    case 2:
        return 9;
    }
    sWork_dwc_ranking.state = 2;
    DWCi_RnkCheckTimeout(-1);
    return 0;
}

#pragma thumb reset
