#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern void *data_02115168;
void func_0203b3e4(void *p, u8 a, u8 b, u8 c, s32 d, void *buf);
void func_0206c650(void *p, s32 v);

void func_02055128(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x40];
    func_0203b3e4(data_02115168, 0, 3, 0xaf, 0xffffff, buf);
    func_0206c650(p1->f14, 0);
}

#pragma thumb reset
