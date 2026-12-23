#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020050b4_Item {
    u32 unk0;
    u32 key;
    s32 refCount;
} UnkStruct_020050b4_Item;

typedef struct UnkStruct_020050b4_Entry {
    u32 key;
    UnkStruct_020050b4_Item *item;
} UnkStruct_020050b4_Entry;

typedef struct UnkStruct_020050b4 {
    s32 count;
    u32 unk4;
    UnkStruct_020050b4_Entry *entries;
} UnkStruct_020050b4;

static inline BOOL Find2(UnkStruct_020050b4 *table, u32 key, s32 *out) {
    s32 hi, lo, mid;
    if (table->count == 0) {
        *out = 0;
    } else {
        hi = table->count - 1;
        lo = 0;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (key > table->entries[mid].key) {
                lo = mid + 1;
            } else if (key < table->entries[mid].key) {
                hi = mid - 1;
            } else {
                *out = mid;
                return TRUE;
            }
        }
        *out = lo;
    }
    return FALSE;
}
static inline s32 Find(UnkStruct_020050b4 *table, u32 key) {
    s32 pos;
    Find2(table, key, (s32 *)&pos);
    return pos;
}

static inline void Insert(UnkStruct_020050b4 *table, s32 pos, u32 key, UnkStruct_020050b4_Item *item) {
    UnkStruct_020050b4_Entry e;
    s32 i;
    e.key = key;
    e.item = item;
    table->count++;
    for (i = table->count - 1; i > pos; i--) {
        { UnkStruct_020050b4_Entry *s = &table->entries[(u32)(i - 1)]; UnkStruct_020050b4_Entry *d = &table->entries[i]; d->key = s->key; d->item = s->item; }
    }
    { UnkStruct_020050b4_Entry *d = &table->entries[pos]; d->key = ((volatile UnkStruct_020050b4_Entry*)&e)->key; d->item = ((volatile UnkStruct_020050b4_Entry*)&e)->item; }
}

void AssetCache_Add(UnkStruct_020050b4 *table, UnkStruct_020050b4_Item *item) {
    volatile u32 pad[2];
    s32 pos;
    u32 key;
    (void)&pad;
    item->refCount++;
    key = item->key;
    pos = Find(table, key);
    Insert(table, pos, key, item);
}

#pragma thumb reset
