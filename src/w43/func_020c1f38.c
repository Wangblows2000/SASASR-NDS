#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMtx_021252cc {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 tx;
    s32 ty;
} UnkMtx_021252cc;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    u32 unk8;
    u32 idx;
} UnkStruct_0212513c;

extern UnkStruct_0212513c data_0212513c;
extern u32 data_0212514c[];
extern UnkMtx_021252cc data_021252cc[];
extern UnkMtx_021252cc data_021255cc[];

void func_020c1f38(void) {
    if (data_0212513c.flag) {
        data_021252cc[data_0212513c.idx].tx = 0;
        data_021252cc[data_0212513c.idx].ty = 0;
    } else {
        UnkMtx_021252cc *m = &data_021252cc[data_0212513c.idx];
        m->a = 0x1000;
        m->b = 0;
        m->c = 0;
        m->d = 0x1000;
        m->tx = 0;
        m->ty = 0;
        data_021255cc[data_0212513c.idx] = *m;
    }
    data_0212514c[data_0212513c.idx] = 0;
}

#pragma thumb reset
