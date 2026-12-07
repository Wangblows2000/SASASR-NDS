// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_02005c60_Rec {
    u32 key;
    u32 unk4;
    void *obj;
    u8 unkC[0xc];
    s32 refCount;
} UnkStruct_02005c60_Rec;

typedef struct UnkStruct_02005c60_Entry {
    u32 key;
    UnkStruct_02005c60_Rec *recs;
    s32 numRecs;
    s32 refCount;
} UnkStruct_02005c60_Entry;

typedef struct UnkStruct_02005c60 {
    UnkStruct_02005c60_Entry entries[64];
    s32 count;
} UnkStruct_02005c60;

void func_02005650(void *obj);
void func_02005334(void *obj);
void func_02038344(void *p);

static inline UnkStruct_02005c60_Entry *FindEntry(UnkStruct_02005c60 *m, UnkStruct_Handle4 h) {
    s32 i;
    if (h.v == (u32)-1) {
        return NULL;
    }
    for (i = 0; i < m->count; i++) {
        UnkStruct_02005c60_Entry *e = &m->entries[i];
        if (e->key == h.v) {
            return e;
        }
    }
    return NULL;
}

static inline s32 FindRec(UnkStruct_02005c60_Entry *e, UnkStruct_Handle4 h) {
    s32 i;
    for (i = 0; i < e->numRecs; i++) {
        UnkStruct_02005c60_Rec *r = &e->recs[i];
        if (r->key == h.v) {
            return i;
        }
    }
    return -1;
}

s32 func_02005c60(UnkStruct_02005c60 *m, UnkStruct_Handle4 a, UnkStruct_Handle4 b) {
    UnkStruct_02005c60_Entry *e = FindEntry(m, a);
    s32 idx = FindRec(e, b);
    void *obj;

    e->recs[idx].refCount--;
    if (e->recs[idx].refCount == 0) {
        func_02005650(e->recs[idx].obj);
        obj = e->recs[idx].obj;
        if (obj != NULL) {
            func_02005334(obj);
            func_02038344(obj);
        }
        e->recs[idx].obj = NULL;
    }
    return e->recs[idx].refCount;
}

#pragma thumb reset
