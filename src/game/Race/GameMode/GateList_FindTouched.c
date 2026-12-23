#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

BOOL GateList_IsTouching(UnkObjList_02020ee8 *, void *, void *);

s32 GateList_FindTouched(UnkObjList_02020ee8 *p, void *arg) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->flags[i] == 0 && GateList_IsTouching(p, arg, p->items[i])) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
