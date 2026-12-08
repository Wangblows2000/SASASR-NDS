#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

extern W43Mtx22 data_021255cc[];
extern u32 data_0212514c[];
void func_020c2cf0(const W43Mtx22 *a, const W43Mtx22 *b, W43Mtx22 *out);

void func_020c2a80(s32 x, s32 y, u32 z) {
    if (data_0212513c.flag) {
        u32 idx = data_0212513c.idx;
        data_021252cc[idx].tx += x;
        data_021252cc[idx].ty += y;
        data_0212514c[idx] += z;
    } else {
        W43Mtx22 m;
        m.a = 0x1000;
        m.b = 0;
        m.c = 0;
        m.d = 0x1000;
        m.ty = y;
        m.tx = x;
        func_020c2cf0(&m, &data_021252cc[data_0212513c.idx], &data_021252cc[data_0212513c.idx]);
        func_020c2cf0(&m, &data_021255cc[data_0212513c.idx], &data_021255cc[data_0212513c.idx]);
        data_0212514c[data_0212513c.idx] += z;
    }
}

#pragma thumb reset
