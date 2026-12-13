#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
void func_02064ae4(void *p, s32 a, s32 b, s32 c, s32 d, u8 e, s32 f, BOOL g);

void func_02055a48(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    if (p1->mode > 5) {
        func_02064ae4(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4], v[5], TRUE);
    } else {
        /* volatile read keeps the two call sequences from being merged */
        func_02064ae4(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], ((volatile s32 *)v)[3], v[4], -1, TRUE);
    }
}

#pragma thumb reset
