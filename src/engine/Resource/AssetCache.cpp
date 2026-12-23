// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Resource/AssetCache.h"
#include "game/Entities/EntityManager.h"

#pragma thumb on

struct UnkStruct_020051b0_Obj {
    virtual void f0();
    virtual void f1();
    UnkStruct_Handle4 key;
    s32 refCount;
};

typedef struct UnkStruct_020051b0_Entry_AssetCache_Release {
    u32 key;
    UnkStruct_020051b0_Obj *obj;
} UnkStruct_020051b0_Entry_AssetCache_Release;

struct UnkStruct_020051b0_AssetCache_Release {
    s32 count;
    s32 unk4;
    UnkStruct_020051b0_Entry_AssetCache_Release *entries;
};

static inline BOOL Find_020051b0(UnkStruct_020051b0_AssetCache_Release *m, UnkStruct_Handle4 key, s32 *outIdx) {
    s32 hi, lo, mid;
    if (m->count == 0) {
        *outIdx = 0;
    } else {
        hi = m->count - 1;
        lo = 0;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (key.v > m->entries[mid].key) {
                lo = mid + 1;
            } else if (key.v < m->entries[mid].key) {
                hi = mid - 1;
            } else {
                *outIdx = mid;
                return TRUE;
            }
        }
        *outIdx = lo;
    }
    return FALSE;
}

static inline s32 IndexOf_020051b0(UnkStruct_020051b0_AssetCache_Release *m, UnkStruct_Handle4 key) {
    s32 idx;
    if (Find_020051b0(m, key, (s32 *)&idx)) {
        return idx;
    }
    return -1;
}

extern "C" s32 AssetCache_Release(UnkStruct_020051b0_AssetCache_Release *m, UnkStruct_020051b0_Obj *obj) {
    s32 idx;
    s32 i;
    s32 r;
    if (obj == NULL) {
        return -1;
    }
    idx = IndexOf_020051b0(m, obj->key);
    if (idx == -1) {
        return -1;
    }
    r = --obj->refCount;
    if (r != 0) {
        return r;
    }
    {
        if (obj != NULL) {
            obj->f1();
        }
        m->count--;
        for (i = idx; i < m->count; i++) {
            m->entries[i] = m->entries[i + 1];
        }
    }
    return 0;
}

void AssetCache_Clear(UnkStruct_02005254 *table) {
    s32 i;
    for (i = 0; i < table->count; i++) {
        UnkStruct_02005254_Obj *obj = table->entries[i].obj;
        if (obj != NULL) {
            obj->vtbl->unk4(obj);
        }
    }
    table->count = 0;
}

#pragma thumb reset

