#include <nitro/types.h>

typedef struct {
    u32 n;
    u32 f4;
    u32 a[6];
    u32 b[6];
    u32 f38;
} UnkArg_020e0408;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 pad[0xc];
    u32 f3c;
    u32 f40;
    u32 f44;
} UnkState_020e0408;

extern UnkState_020e0408 data_0212c480;
extern u32 data_0212c48c[];
extern u32 data_0212c4a4[];

BOOL func_020e04ec(void);
void func_020e04d4(void);
void func_020e0510(UnkState_020e0408 *p);

#pragma optimization_level 2
#pragma opt_common_subs off
#pragma thumb on
void func_020e0408(UnkArg_020e0408 *p)
{
    u32 i;
    u32 j;
    u32 v;

    if (!func_020e04ec()) {
        return;
    }
    func_020e04d4();
    for (i = 0; i < p->n; i++) {
        if (p->a[i] == 0 || p->a[i] > 15) {
            return;
        }
    }
    for (i = 0; i < p->n - 1; i++) {
        if (p->b[i] == 0 || p->a[i] > p->b[i]) {
            return;
        }
    }
    if (p->f4 < 15) {
        return;
    }
    v = p->f4;
    v = v * 0x82ea >> 6;
    data_0212c480.f8 = v / 10 - 0x13;
    data_0212c480.f40 = p->f38;
    data_0212c480.f44 = 0;
    data_0212c480.f0 = 0;
    for (j = 0; j < 6; j++) {
        v = p->a[j];
        v = v * 0x82ea >> 6;
        data_0212c48c[j] = v / 10 - 0x13;
        v = p->b[j];
        v = v * 0x82ea >> 6;
        data_0212c4a4[j] = v / 10 - 0x13;
    }
    data_0212c480.f4 = p->n * 2 - 1;
    data_0212c480.f3c = 1;
    func_020e0510(&data_0212c480);
}
#pragma thumb reset
