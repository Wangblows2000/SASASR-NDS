// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/resmgr.h>

#pragma thumb on

typedef struct UnkStruct_02005e6c_Obj {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} UnkStruct_02005e6c_Obj;

u32 ResourceManager_GetDataSize(UnkStruct_ResMgr *m, UnkStruct_Handle4 a, UnkStruct_Handle4 b) {
    UnkStruct_ResEntry *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    return ((UnkStruct_02005e6c_Obj *)e->recs[idx].obj)->unk8;
}

#pragma thumb reset
