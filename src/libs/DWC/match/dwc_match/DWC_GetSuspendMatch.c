#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x1c];
    u32 unk1C;
    u8 pad20[8];
    s32 unk28;
} UnkStruct_020996c0;

UnkStruct_020996c0 *DWCi_GetMatchCnt(void);
BOOL DWCi_GetHostState(void);
u32 DWC_GetAIDBitmap(void);
BOOL DWCi_IsOwnSuspendValid(void);
s32 DWC_GetMyAID(void);

s32 DWC_GetSuspendMatch(void) {
    s32 r = -1;
    u32 m;
    if (DWCi_GetMatchCnt() == NULL) {
        return 0;
    }
    if (!DWCi_GetHostState()) {
        return 0;
    }
    m = DWCi_GetMatchCnt()->unk1C;
    m &= DWC_GetAIDBitmap();
    if (!DWCi_IsOwnSuspendValid()) {
        m &= ~(1 << DWC_GetMyAID());
    }
    if ((DWC_GetAIDBitmap() ^ m) == 0) {
        r = 1;
    } else if ((DWC_GetAIDBitmap() & m) == 0) {
        r = 0;
    }
    if (r != -1) {
        DWCi_GetMatchCnt()->unk28 = (r == 1);
    }
    return DWCi_GetMatchCnt()->unk28;
}

#pragma thumb reset
