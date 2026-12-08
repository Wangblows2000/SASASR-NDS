#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} UnkRec_020fdb00;

typedef struct {
    u8 v[14];
} UnkTab_020fdb34;

extern UnkTab_020fdb34 data_020fdb34;
extern UnkRec_020fdb00 data_020fdb00[];
void func_0207c964(s32 mode, s32 a, s32 c, s32 b);

void func_02085138(void) {
    UnkTab_020fdb34 tab = data_020fdb34;
    UnkRec_020fdb00 r;
    s32 v = tab.v[data_0212030c.f0];
    if (v >= 3) {
        func_0207c964(3, data_020fdb00[v].a, data_020fdb00[v].c, data_020fdb00[v].b);
        return;
    }
    r = data_020fdb00[v];
    r.b += (u16)(data_0212030c.f2 * 0x1d);
    func_0207c964(1, r.a, r.c, r.b);
}

#pragma thumb reset
