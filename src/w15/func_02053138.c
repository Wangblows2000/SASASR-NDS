#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern void *data_021145d4;
BOOL func_020060d4(void *p);

void func_02053138(s32 p0, UnkStruct_w15arg *p1) {
    if (func_020060d4(data_021145d4)) {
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
