// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    s32 type;
} UnkItem_0200cf10;

typedef struct {
    void *f0;
    u8 pad4[0x18];
    s32 count;
    s32 cap;
    UnkItem_0200cf10 **items;
} UnkList_0200cf10;

extern u8 HudMinimap_vtable[];
extern UnkList_0200cf10 *gMinimap;

void MinimapBackground_dtor(void *);
void _ZdlPv(void *);
void MinimapItem_dtor(void *);

typedef struct {
    void *vt;
    u8 pad4[0x2c];
    void *obj;
    u8 pad34[4];
    UnkItem_0200cf10 item;
} UnkStruct_0200cf10;

static inline void ListRemove(UnkList_0200cf10 *list, UnkItem_0200cf10 *item) {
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

UnkStruct_0200cf10 *HudMinimap_deletingDtor(UnkStruct_0200cf10 *p) {
    void *obj;
    p->vt = HudMinimap_vtable;
    obj = p->obj;
    if (obj != NULL) {
        MinimapBackground_dtor(obj);
        _ZdlPv(obj);
    }
    ListRemove(gMinimap, &p->item);
    MinimapItem_dtor(&p->item);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
