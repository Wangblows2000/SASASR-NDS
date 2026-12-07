#include <nitro/types.h>
#include "w16/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
void func_02064ac0(void *p, s32 a, s32 b, s32 c, u8 d, BOOL e);
BOOL func_02064b60(void *p, s32 a);
void func_0206c650(void *p, s32 v);

void func_02055ac4(UnkObj_w16 *o, UnkArg_w16 *p1) {
    if (p1->flag) {
        s32 *v = p1->val;
        if (p1->mode > 4) {
            func_02064ac0(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4] != 0);
        } else {
            func_02064ac0(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], TRUE);
        }
        o->state = 2;
        func_0206c650(p1->f14, 0);
    } else if (func_02064b60(data_02118c0c, p1->val[0])) {
        func_0206c650(p1->f14, 1);
    } else {
        o->state = 2;
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
