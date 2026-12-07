#ifndef W1_RESMGR_H
#define W1_RESMGR_H
#include <nitro/types.h>
#include <w1/handle.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

typedef struct UnkStruct_ResPair {
    u32 unk0;
    u32 unk4;
} UnkStruct_ResPair;

typedef struct UnkStruct_ResRec {
    u32 key;
    u32 unk4;
    void *obj;
    u32 unkC;
    UnkStruct_ResPair unk10;
    s32 refCount;
} UnkStruct_ResRec;

typedef struct UnkStruct_ResEntry {
    u32 key;
    UnkStruct_ResRec *recs;
    s32 numRecs;
    s32 refCount;
} UnkStruct_ResEntry;

typedef struct UnkStruct_ResMgr {
    UnkStruct_ResEntry entries[64];
    s32 count;
} UnkStruct_ResMgr;

static inline UnkStruct_ResEntry *ResMgr_FindEntry(UnkStruct_ResMgr *m, UnkStruct_Handle4 h) {
    s32 i;
    if (h.v == (u32)-1) {
        return NULL;
    }
    for (i = 0; i < m->count; i++) {
        UnkStruct_ResEntry *e = &m->entries[i];
        if (e->key == h.v) {
            return e;
        }
    }
    return NULL;
}

static inline s32 ResMgr_FindRec(UnkStruct_ResEntry *e, UnkStruct_Handle4 h) {
    s32 i;
    for (i = 0; i < e->numRecs; i++) {
        UnkStruct_ResRec *r = &e->recs[i];
        if (r->key == h.v) {
            return i;
        }
    }
    return -1;
}

#ifdef __cplusplus
}
#endif
#endif
