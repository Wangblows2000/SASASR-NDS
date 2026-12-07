#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

BOOL func_02020fd0(UnkObjList_02020ee8 *, void *, void *);

s32 func_02020f90(UnkObjList_02020ee8 *p, void *arg) {
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->flags[i] == 0 && func_02020fd0(p, arg, p->items[i])) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
