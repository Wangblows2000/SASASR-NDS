// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "engine/Resource/AssetCache.h"
#include "engine/Core/NameHash.h"
#include "engine/Model/ModelAnim.h"

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

static inline BOOL Search(UnkStruct_02005138 *table, NameHash key, s32 *outIdx) {
    s32 hi;
    s32 lo;
    s32 mid;
    if (table->count == 0) {
        *outIdx = 0;
    } else {
        hi = table->count - 1;
        lo = 0;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (key.hash > table->entries[mid].key) {
                lo = mid + 1;
            } else if (key.hash < table->entries[mid].key) {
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

static inline s32 Find(UnkStruct_02005138 *table, NameHash key) {
    s32 idx;
    if (!Search(table, key, &idx)) {
        return -1;
    }
    return idx;
}

ModelAnim *AssetCache_Find(UnkStruct_02005138 *table, NameHash key) {
    s32 idx = Find(table, key);
    if (idx != -1) {
        table->entries[idx].item->refCount++;
        return table->entries[idx].item;
    }
    return NULL;
}

#pragma thumb reset
