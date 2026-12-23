#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_IsError(void);
s32 DWCi_RankingSessionProcess(void);
BOOL DWCi_RnkCheckTimeout(s32);
void DWCi_RankingSessionCancel(void);
void DWCi_SetError(s32, s32);
extern s32 sWork_dwc_ranking;

s32 DWC_RnkProcess(void) {
    s32 *st = &sWork_dwc_ranking;
    if (DWCi_IsError()) {
        return 1;
    }
    if (*st == 5) {
        return 0xf;
    }
    if (*st != 2 && *st != 3) {
        return 0xe;
    }
    switch (DWCi_RankingSessionProcess()) {
    case 1:
        *st = 6;
        break;
    case 0:
        *st = 6;
        break;
    case 2:
    case 3:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (DWCi_RnkCheckTimeout(30000)) {
            DWCi_RankingSessionCancel();
            *st = 5;
            DWCi_SetError(7, 0xfffe80ea);
            return 0xf;
        }
        break;
    case 8:
        *st = 4;
        break;
    }
    return 0;
}

#pragma thumb reset
