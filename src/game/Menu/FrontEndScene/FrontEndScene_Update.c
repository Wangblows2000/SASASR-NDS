#include <w12/sndset.h>

#pragma thumb on

void FrontEndModel_Update(UnkStruct_sndset_item *);
void FrontEndCamera_Update(void *);

void FrontEndScene_Update(UnkStruct_sndset *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            FrontEndModel_Update(&o->items[i]);
        }
    }
    FrontEndCamera_Update((u8 *)o + 0x1a0);
}

#pragma thumb reset
