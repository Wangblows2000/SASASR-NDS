// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/resmgr.h>

#pragma thumb on

BOOL ResourceManager_HasResource(UnkStruct_ResMgr *m, UnkStruct_Handle4 a, UnkStruct_Handle4 b) {
    UnkStruct_ResEntry *e = ResMgr_FindEntry(m, a);
    if (e == NULL) {
        return FALSE;
    }
    if (ResMgr_FindRec(e, b) < 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
