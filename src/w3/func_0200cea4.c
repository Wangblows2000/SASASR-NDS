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

extern u8 data_02103a38[];
extern UnkList_0200cea4 *data_02114600;

void func_02006ad4(void *);
void func_02038344(void *);
void func_0200d284(void *);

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

UnkStruct_0200cea4 *func_0200cea4(UnkStruct_0200cea4 *p) {
    void *obj;
    p->vt = data_02103a38;
    obj = p->obj;
    if (obj != NULL) {
        func_02006ad4(obj);
        func_02038344(obj);
    }
    ListRemove(data_02114600, &p->item);
    func_0200d284(&p->item);
    return p;
}

#pragma thumb reset
