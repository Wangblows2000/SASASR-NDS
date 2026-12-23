// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_02005138_Item {
    u32 unk0;
    u32 key;
    s32 refCount;
} UnkStruct_02005138_Item;

typedef struct UnkStruct_02005138_Entry {
    u32 key;
    UnkStruct_02005138_Item *item;
} UnkStruct_02005138_Entry;

typedef struct UnkStruct_02005138 {
    s32 count;
    u32 unk4;
    UnkStruct_02005138_Entry *entries;
} UnkStruct_02005138;

static inline BOOL Search(UnkStruct_02005138 *table, UnkStruct_Handle4 key, s32 *outIdx) {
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
            if (key.v > table->entries[mid].key) {
                lo = mid + 1;
            } else if (key.v < table->entries[mid].key) {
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

static inline s32 Find(UnkStruct_02005138 *table, UnkStruct_Handle4 key) {
    s32 idx;
    if (!Search(table, key, &idx)) {
        return -1;
    }
    return idx;
}

UnkStruct_02005138_Item *AssetCache_Find(UnkStruct_02005138 *table, UnkStruct_Handle4 key) {
    s32 idx = Find(table, key);
    if (idx != -1) {
        table->entries[idx].item->refCount++;
        return table->entries[idx].item;
    }
    return NULL;
}

#pragma thumb reset
