#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

extern u8 data_02118c0c[];
BOOL func_02064b60(void *p, s32 a);

void func_02055b50(s32 p0, UnkStruct_w15arg *p1) {
    UnkVar_w15 t;
    BOOL r = FALSE;
    if (func_02064b60(data_02118c0c, p1->val[0])) {
        r = TRUE;
    }
    t.a = r;
    t.b = 3;
    func_0206c61c(p1->f14, &t);
    func_0206c784(&t);
}

#pragma thumb reset
