#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

void func_02054ebc(void *src, void *buf, s32 size);
void func_0206c650(void *p, s32 v);

void func_02054fa0(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x200];
    func_02054ebc(p1->val, buf, sizeof(buf));
    func_0206c650(p1->f14, 0);
}

#pragma thumb reset
