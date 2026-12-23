/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_RankingSessionShutdown();
extern u8 sWork_dwc_ranking[];

s32 DWC_RnkShutdown(void) {
    DWCi_RankingSessionShutdown();
    *(u32 *)sWork_dwc_ranking = 0;
    return 0;
}

#pragma thumb reset
