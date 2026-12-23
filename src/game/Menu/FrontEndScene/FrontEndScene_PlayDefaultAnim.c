#include <w12/sndset.h>

#pragma thumb on

void FrontEndModel_PlayDefaultAnim(UnkStruct_sndset_item *);

void FrontEndScene_PlayDefaultAnim(UnkStruct_sndset *o, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.v;
            if (*e == key.v) {
                FrontEndModel_PlayDefaultAnim(&o->items[i]);
                return;
            }
        }
    }
}

#pragma thumb reset
