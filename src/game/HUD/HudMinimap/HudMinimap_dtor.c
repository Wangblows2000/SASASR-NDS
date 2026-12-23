// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    s32 type;
} UnkItem_0200cea4;

typedef struct {
    void *f0;
    u8 pad4[0x18];
    s32 count;
    s32 cap;
    UnkItem_0200cea4 **items;
} UnkList_0200cea4;

extern u8 HudMinimap_vtable[];
extern UnkList_0200cea4 *gMinimap;

void MinimapBackground_dtor(void *);
void _ZdlPv(void *);
void MinimapItem_dtor(void *);

typedef struct {
    void *vt;
    u8 pad4[0x2c];
    void *obj;
    u8 pad34[4];
    UnkItem_0200cea4 item;
} UnkStruct_0200cea4;

static inline void ListRemove(UnkList_0200cea4 *list, UnkItem_0200cea4 *item) {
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

UnkStruct_0200cea4 *HudMinimap_dtor(UnkStruct_0200cea4 *p) {
    void *obj;
    p->vt = HudMinimap_vtable;
    obj = p->obj;
    if (obj != NULL) {
        MinimapBackground_dtor(obj);
        _ZdlPv(obj);
    }
    ListRemove(gMinimap, &p->item);
    MinimapItem_dtor(&p->item);
    return p;
}

#pragma thumb reset
