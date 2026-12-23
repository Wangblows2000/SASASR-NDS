#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
    u64 tick;
} UnkStruct_02120414;
u64 OS_GetTick(void);
u64 _ll_udiv(u64, u64);
extern UnkStruct_02120414 sWork_dwc_ranking;

BOOL DWCi_RnkCheckTimeout(u32 ms) {
    BOOL r;
    u64 e;
    if (ms == 0xffffffff) {
        sWork_dwc_ranking.tick = OS_GetTick();
        return TRUE;
    }
    e = _ll_udiv((OS_GetTick() - sWork_dwc_ranking.tick) << 6, 0x82ea);
    r = FALSE;
    if (ms < e) {
        r = TRUE;
    }
    return r;
}

#pragma thumb reset
