#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Ent *DWCi_NodeInfoList_GetSelf(void);
u64 OS_GetTick(void);
s32 DWCi_NodeInfoList_GetCount(void);
W33Ent *DWCi_NodeInfoList_GetByIndex(s32 idx);
BOOL DWCi_GetGT2ConnectionByAid(u8 aid);

u64 DWCi_GetNextMeshMakingTick(void) {
    W33Ent *self;
    s32 n;
    s32 pos;
    u64 t;
    s32 i;
    W33Ent *e;

    self = DWCi_NodeInfoList_GetSelf();
    t = OS_GetTick();
    t += 0x17f898;
    n = 0;
    pos = 0;
    if (DWCi_NodeInfoList_GetCount() > 2) {
        for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
            e = DWCi_NodeInfoList_GetByIndex(i);
            if (self == e) {
                pos = i;
            } else {
                DWCi_GetGT2ConnectionByAid(e->unk16);
                if (DWCi_GetGT2ConnectionByAid(e->unk16)) {
                    n++;
                }
            }
        }
    }
    t += (s64)n * 0x17f898ULL;
    t += ((s64)((DWCi_NodeInfoList_GetCount() - 1 - pos) * 6000) * 0x82eaULL) >> 6;
    return t;
}

#pragma thumb reset
