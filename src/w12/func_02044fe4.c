#include <w12/wl.h>

#pragma thumb on

void func_020756b4(u32 *, u32 *);
void func_02075730(void);
void func_02040444(u32, u32);

void func_02044fe4(UnkStruct_wl *o, BOOL a, BOOL b, BOOL c, BOOL d) {
    u32 x;
    u32 y;
    u32 prev;
    u32 cur;
    u32 bits;
    u32 i;
    func_020756b4(&x, &y);
    if (y == 1 || (!a && d && !c && b)) {
        func_02075730();
        func_02040444(o->unkc, 5);
        o->state = 4;
        return;
    }
    if (a) {
        func_02044088(o);
        return;
    }
    if (b && c) {
        o->state = 4;
        return;
    }
    if (!b) {
        if (c) {
            o->state = 7;
            func_02045098(o, func_02091814());
        }
        prev = func_02041f9c(o->h);
        cur = func_02091898();
        bits = cur & (prev ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & bits) {
                func_02045098(o, i);
            }
        }
        o->h->unkd8 = func_02092564();
    }
}

#pragma thumb reset
