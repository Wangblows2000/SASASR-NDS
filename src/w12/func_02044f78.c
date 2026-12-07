#include <w12/wl.h>

#pragma thumb on

void func_02044f78(UnkStruct_wl *o, BOOL a, BOOL b, BOOL c) {
    u32 prev;
    u32 cur;
    u32 bits;
    u32 i;
    if (a) {
        func_02044088(o);
        return;
    }
    if (b && c) {
        o->state = 4;
        return;
    }
    if (!b) {
        func_02045098(o, func_02091814());
        prev = func_02041f9c(o->h);
        cur = func_02091898();
        bits = cur & (prev ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & bits) {
                func_02045098(o, i);
            }
        }
        o->h->unkd8 = func_02092564();
        o->state = 7;
    }
}

#pragma thumb reset
