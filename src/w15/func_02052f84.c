#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern void *data_027e0064;
BOOL func_02015ce0(void *p);

void func_02052f84(s32 p0, UnkStruct_w15arg *p1) {
    if (func_02015ce0(data_027e0064)) {
        UnkVar_w15 t;
        t.a = 1;
        t.b = 2;
        func_0206c61c(p1->f14, &t);
        func_0206c784(&t);
    } else {
        UnkVar_w15 t;
        t.a = 0;
        t.b = 2;
        func_0206c61c(p1->f14, &t);
        func_0206c784(&t);
    }
}

#pragma thumb reset
