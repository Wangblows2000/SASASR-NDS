// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02005254_Obj UnkStruct_02005254_Obj;

typedef struct UnkStruct_02005254_Vtbl {
    void *unk0;
    void (*unk4)(UnkStruct_02005254_Obj *self);
} UnkStruct_02005254_Vtbl;

struct UnkStruct_02005254_Obj {
    UnkStruct_02005254_Vtbl *vtbl;
};

typedef struct UnkStruct_02005254_Entry {
    u32 key;
    UnkStruct_02005254_Obj *obj;
} UnkStruct_02005254_Entry;

typedef struct UnkStruct_02005254 {
    s32 count;
    u32 unk4;
    UnkStruct_02005254_Entry *entries;
} UnkStruct_02005254;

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
