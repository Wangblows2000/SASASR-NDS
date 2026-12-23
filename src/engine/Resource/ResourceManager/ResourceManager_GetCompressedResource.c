#include <nitro/types.h>
#include <w1/resmgr.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    void *unk4;
} UnkObj_02005bbc;

void *_Znwm(u32 size);
void *FileReader_ctor(void *p);
BOOL FileReader_LoadById(void *obj, UnkStruct_ResPair *pair, u32 a, u32 b);

/* The entry lookup goes through a second inline level; called directly, the
 * entry pointer and the record offset swap r4/r5. */
static inline UnkStruct_ResEntry *GetEntry(UnkStruct_ResMgr *m, UnkStruct_Handle4 h) {
    return ResMgr_FindEntry(m, h);
}

void *ResourceManager_GetCompressedResource(UnkStruct_ResMgr *m, UnkStruct_Handle4 a, UnkStruct_Handle4 b) {
    UnkStruct_ResEntry *e = GetEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    if (e->recs[idx].refCount == 0) {
        void *p = _Znwm(0x1c);
        if (p != NULL) {
            p = FileReader_ctor(p);
        }
        e->recs[idx].obj = p;
        if (!FileReader_LoadById(e->recs[idx].obj, &e->recs[idx].unk10, 0, 1)) {
            for (;;) {
            }
        }
    }
    e->recs[idx].refCount++;
    return ((UnkObj_02005bbc *)e->recs[idx].obj)->unk4;
}

#pragma thumb reset
