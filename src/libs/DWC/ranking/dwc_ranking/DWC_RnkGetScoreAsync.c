#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 f4;
} UnkStruct_02120414;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} UnkCfg_0208f0d4;

extern UnkStruct_02120414 sWork_dwc_ranking;

BOOL DWCi_IsError(void);
s32 DWCi_RankingSessionGetAsync(s32 mode, u32 size, u32 a, void *p, UnkCfg_0208f0d4 *cfg);
void DWCi_RnkCheckTimeout(s32 v);

s32 DWC_RnkGetScoreAsync(s32 mode, u32 size, void *p, UnkCfg_0208f0d4 *cfg) {
    s32 r;

    if (DWCi_IsError()) {
        return 1;
    }
    if (sWork_dwc_ranking.state != 1 && sWork_dwc_ranking.state != 4) {
        return 10;
    }
    if (size > 1000 || cfg == 0) {
        return 2;
    }
    switch (mode) {
    case 0:
        if (cfg->f0 != 8) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        break;
    case 1:
        if (cfg->f0 != 12) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 30 || cfg->f8 == 0) {
            return 2;
        }
        break;
    case 2:
    case 4:
    case 5:
        if (cfg->f0 != 12) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 30 || cfg->f8 <= 1) {
            return 2;
        }
        break;
    case 3:
        if (cfg->f0 != 0x10c) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 65 || cfg->f8 <= 1) {
            return 2;
        }
        break;
    }
    r = DWCi_RankingSessionGetAsync(mode, size, sWork_dwc_ranking.f4, p, cfg);
    switch (r) {
    case 3:
        return 11;
    case 2:
        return 12;
    }
    sWork_dwc_ranking.state = 3;
    DWCi_RnkCheckTimeout(-1);
    return 0;
}

#pragma thumb reset
