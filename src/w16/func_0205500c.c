#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern void *data_02115168;
void func_02054ebc(void *src, void *buf, s32 size);
void func_0203b3e4(void *p, u8 a, u8 b, u8 c, s32 d, void *buf);
void func_0206c650(void *p, s32 v);

void func_0205500c(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x40];
    s32 *v;
    func_02054ebc(&p1->val[4], buf, 0x200);
    v = p1->val;
    func_0203b3e4(data_02115168, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], buf);
    func_0206c650(p1->f14, 0);
}

#pragma thumb reset
