#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 *unk8;
} UnkStruct_0208ef90;
BOOL DWCi_IsError(void);
u32 *DWCi_RankingSessionGetResponse(u32 *);
extern s32 sWork_dwc_ranking;

s32 DWCi_RnkGetResponse(UnkStruct_0208ef90 *out) {
    u32 n;
    u32 *p;
    if (DWCi_IsError()) {
        return 1;
    }
    if (sWork_dwc_ranking != 4) {
        return 0x11;
    }
    p = DWCi_RankingSessionGetResponse(&n);
    if (n == 0) {
        return 0x12;
    }
    out->unk0 = n;
    out->unk4 = *p;
    out->unk8 = p + 1;
    return 0;
}

#pragma thumb reset
