// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

typedef struct UnkEnt_021251cc {
    u16 unk0;
    u16 order;
    u16 state;
    u16 unk6;
} UnkEnt_021251cc;

extern "C" {
extern W43Mtx22 data_021255cc[];
extern UnkEnt_021251cc data_021251cc[];
void func_020c2cf0(const W43Mtx22 *a, const W43Mtx22 *b, W43Mtx22 *out);
void func_020c2c20(s32 sinv, s32 cosv);
}

static inline BOOL IsMarked(void) {
    return !data_0212513c.flag && *(u16 *)&data_02113a38 != 0xfffe ? TRUE : FALSE;
}

void func_020c2c20(s32 sinv, s32 cosv) {
    W43Mtx22 m;
    UnkEnt_021251cc *e;
    m.b = sinv;
    m.c = -sinv;
    m.tx = 0;
    m.ty = 0;
    m.a = cosv;
    m.d = cosv;
    func_020c2cf0(&m, &data_021252cc[data_0212513c.idx], &data_021252cc[data_0212513c.idx]);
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
