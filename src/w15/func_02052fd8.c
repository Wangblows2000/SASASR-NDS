#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"
#include "w15/g.h"

#pragma thumb on

extern void *data_027e018c;
BOOL func_02015ca0(UnkG_w15 *p);
void *func_02043154(void *p);
void func_0204178c(void *p, UnkGElem_w15 *e);

void func_02052fd8(s32 p0, UnkStruct_w15arg *p1) {
    if (func_02015ca0(data_027e0064)) {
        UnkVar_w15 t;
        UnkG_w15 *g = data_027e0064;
        func_0204178c(func_02043154(data_027e018c), &g->arr[g->sel]);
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
