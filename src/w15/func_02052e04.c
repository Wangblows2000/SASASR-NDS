#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/g.h"

#pragma thumb on

extern void *data_027e018c;
void *func_02043154(void *p);
void func_0204178c(void *p, UnkGElem_w15 *e);
void func_0206c650(void *p, s32 v);

void func_02052e04(s32 p0, UnkStruct_w15arg *p1) {
    UnkG_w15 *g;
    data_027e0064->sel = p1->val[0];
    g = data_027e0064;
    func_0204178c(func_02043154(data_027e018c), &g->arr[g->sel]);
    func_0206c650(p1->f14, 0);
}

#pragma thumb reset
