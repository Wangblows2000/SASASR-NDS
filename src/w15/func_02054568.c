#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

extern u8 data_02109024[];
s32 func_0206c43c(void *o, void *name);
void func_0205448c(void *o, UnkVar_w15 *t, s32 id, s32 idx, void *args);
void func_0206b4b4(void *o);

void func_02054568(void *o, s32 a) {
    struct { void *o; s32 a; } args;
    UnkVar_w15 t;
    s32 idx;
    args.a = a;
    args.o = o;
    t.a = 0;
    t.b = 0;
    idx = func_0206c43c(o, data_02109024);
    if (idx != -1) {
        func_0205448c(o, &t, 7, idx, &args);
    }
    func_0206b4b4(o);
    func_0206c784(&t);
}

#pragma thumb reset
