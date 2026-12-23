// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    s32 type;
} UnkItem_0200ccac;

typedef struct {
    void *f0;
    u8 pad4[0x18];
    s32 count;
    s32 cap;
    UnkItem_0200ccac **items;
} UnkList_0200ccac;

void Minimap_RemoveItem(UnkList_0200ccac *list, UnkItem_0200ccac *item) {
    s32 i;
    if (item->type == 1) {
        list->f0 = NULL;
        return;
    }
    for (i = 0; i < list->count; i++) {
        if (list->items[i] == item) {
            if (--list->count != 0) {
                list->items[i] = list->items[list->count];
            }
            return;
        }
    }
}

#pragma thumb reset
