#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

extern W43Mtx22 data_021255cc[];
extern u32 data_0212514c[];

void func_020c2b14(s32 tx, s32 ty, u32 z) {
    u32 idx = data_0212513c.idx;
    data_021252cc[idx].tx = tx;
    data_021252cc[idx].ty = ty;
    if (!data_0212513c.flag) {
        data_021255cc[idx].tx = tx;
        data_021255cc[idx].ty = ty;
    }
    data_0212514c[idx] = z;
}

#pragma thumb reset
