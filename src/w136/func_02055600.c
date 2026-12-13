#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern char data_02109070[];
void func_020d680c(char *dst, const char *fmt, ...);
u32 func_0206c9c0(const char *s);
void func_0206c6e0(void *dst, u32 v);

void func_02055600(s32 p0, UnkStruct_w15arg *p1) {
    char buf[0x20];
    u32 t = *(u32 *)p1->val;
    u32 frac = (u32)(100.0f * ((float)(t % 60) / 60.0f));
    u32 m = t / 3600;
    u32 s = (t % 3600) / 60;
    func_020d680c(buf, data_02109070, m, s, frac);
    func_0206c6e0(p1->f14, func_0206c9c0(buf));
}

#pragma thumb reset
