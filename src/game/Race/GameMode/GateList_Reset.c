#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

void GateList_Reset(UnkObjList_02020ee8 *p) {
    s32 i;
    for (i = 0; i < 100; i++) {
        p->flags[i] = 0;
        p->items[i] = NULL;
    }
    p->count = 0;
    p->f4 = 0;
}

#pragma thumb reset
