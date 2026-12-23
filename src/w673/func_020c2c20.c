#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

typedef struct UnkEnt_021251cc {
    u16 unk0;
    u16 order;
    u16 state;
    u16 unk6;
} UnkEnt_021251cc;

extern W43Mtx22 data_021255cc[];
extern UnkEnt_021251cc data_021251cc[];
void func_020c2cf0(const W43Mtx22 *a, const W43Mtx22 *b, W43Mtx22 *out);

static inline BOOL IsMarked(void) {
    return (BOOL)((!data_0212513c.flag && *(u16 *)&data_02113a38 != 0xfffe) ? TRUE : FALSE);
}

void func_020c2c20(s32 sinv, s32 cosv) {
    W43Mtx22 m;
    UnkEnt_021251cc *e;
    u32 i;

    m.b = sinv;
    m.c = -sinv;
    m.tx = 0;
    m.ty = 0;
    /* index read before the diagonal stores; volatile keeps it there */
    i = *(volatile u32 *)&data_0212513c.idx;
    m.a = cosv;
    m.d = cosv;
    func_020c2cf0(&m, &data_021252cc[i], &data_021252cc[i]);
    func_020c2cf0(&m, &data_021255cc[data_0212513c.idx], &data_021255cc[data_0212513c.idx]);
    if (!IsMarked()) {
        *(u16 *)&data_02113a38 = data_0212513c.idx;
    }
    e = &data_021251cc[(u16)data_0212513c.idx];
    switch (e->state) {
    case 0:
    case 2:
    case 3:
        e->order = data_0212513c.count++;
        e->state = 1;
        break;
    case 1:
        break;
    }
}

#pragma thumb reset
