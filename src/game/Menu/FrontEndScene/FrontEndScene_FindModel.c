#include <w12/sndset.h>

#pragma thumb on

UnkStruct_sndset_item *FrontEndScene_FindModel(UnkStruct_sndset *o, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                return &o->items[i];
            }
        }
    }
    return NULL;
}

#pragma thumb reset
