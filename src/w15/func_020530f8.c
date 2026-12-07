#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern s32 *data_027e0064;

void func_020530f8(s32 p0, UnkStruct_w15arg *p1) {
    UnkVar_w15 t;
    t.a = *data_027e0064;
    t.b = 2;
    func_0206c61c(p1->f14, &t);
    func_0206c784(&t);
}

#pragma thumb reset
