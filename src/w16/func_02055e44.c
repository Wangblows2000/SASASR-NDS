#include <nitro/types.h>
#include "w16/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
BOOL func_02064ed8(void *p, s32 a);
void func_02064ea8(void *p, s32 a, s32 b, BOOL c);
void func_0206c650(void *p, s32 v);

void func_02055e44(UnkObj_w16 *o, UnkArg_w16 *p1) {
    if (!func_02064ed8(data_02118c0c, p1->val[0])) {
        if (p1->mode == 2) {
            func_02064ea8(data_02118c0c, p1->val[0], p1->val[1], TRUE);
        } else {
            BOOL b = TRUE;
            s32 *v = p1->val;
            if (v[2] == 0) {
                b = FALSE;
            }
            func_02064ea8(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], b);
        }
        func_0206c650(p1->f14, 1);
    } else {
        o->state = 2;
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
