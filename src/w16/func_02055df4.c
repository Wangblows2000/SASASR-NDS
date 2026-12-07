#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 data_02118c0c[];
void func_02064e78(void *p, s32 a, s32 b, BOOL c);
void func_02064c74(void *p, s32 a, s32 b);

void func_02055df4(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 2) {
        func_02064e78(data_02118c0c, p1->val[0], p1->val[1], FALSE);
        func_02064c74(data_02118c0c, p1->val[0], p1->val[1]);
    } else {
        BOOL b = TRUE;
        s32 *v = p1->val;
        if (v[2] == 0) {
            b = FALSE;
        }
        func_02064e78(data_02118c0c, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], b);
        func_02064c74(data_02118c0c, p1->val[0], p1->val[1]);
    }
}

#pragma thumb reset
