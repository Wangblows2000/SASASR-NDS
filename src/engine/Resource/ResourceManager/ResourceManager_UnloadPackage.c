// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_02005aac_Entry {
    u32 key;
    void *data;
    u32 unk8;
    s32 refCount;
} UnkStruct_02005aac_Entry;

typedef struct UnkStruct_02005aac {
    UnkStruct_02005aac_Entry entries[64];
    s32 count;
} UnkStruct_02005aac;

void _ZdaPv(void *p);

static inline UnkStruct_02005aac_Entry *Find(UnkStruct_02005aac *m, UnkStruct_Handle4 h, s32 *outIdx) {
    s32 i;
    if (h.v == (u32)-1) {
        return NULL;
    }
    for (i = 0; i < m->count; i++) {
        UnkStruct_02005aac_Entry *e = &m->entries[i];
        if (e->key == h.v) {
            *outIdx = i;
            return e;
        }
    }
    return NULL;
}

void ResourceManager_UnloadPackage(UnkStruct_02005aac *m, UnkStruct_Handle4 h) {
    s32 idx;
    UnkStruct_02005aac_Entry *e = Find(m, h, &idx);
    if (--e->refCount == 0) {
        _ZdaPv(e->data);
        m->count--;
        {
            UnkStruct_02005aac_Entry *src = &m->entries[m->count];
            UnkStruct_02005aac_Entry *dst = &m->entries[idx];
            dst->key = src->key;
            dst->data = src->data;
            dst->unk8 = src->unk8;
            dst->refCount = src->refCount;
        }
    }
}

#pragma thumb reset
