// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/resmgr.h>

#pragma thumb on

u32 ResourceManager_GetFileSize(UnkStruct_ResMgr *m, UnkStruct_Handle4 a, UnkStruct_Handle4 b) {
    UnkStruct_ResEntry *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    return e->recs[idx].unkC;
}

#pragma thumb reset
