// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/resmgr.h>

#pragma thumb on

BOOL ResourceManager_IsPackageLoaded(UnkStruct_ResMgr *m, UnkStruct_Handle4 h) {
    s32 i;
    if (m->count == 0) {
        return FALSE;
    }
    if (h.v == (u32)-1) {
        return FALSE;
    }
    for (i = 0; i < m->count; i++) {
        UnkStruct_ResEntry *e = &m->entries[i];
        if (e->key == h.v) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
