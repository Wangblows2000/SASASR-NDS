#include <nitro/types.h>
#include "w56/vec.h"

typedef struct {
    s32 f0;
    u8 f4[2];
    u8 pad6[2];
    u8 arr[2][0xcc];
    s32 f1a0;
    s32 f1a4;
    W56Vec f1a8;
    W56Vec f1b4;
    W56Vec f1c0;
    W56Vec f1cc;
    fx32 f1d8;
    s32 f1dc;
    s32 f1e0;
    s32 f1e4;
    fx32 f1e8;
    fx32 f1ec;
    fx32 f1f0;
    W56Vec f1f4;
} UnkStruct_02048f14;

extern W56Vec data_02107b84;
extern W56Vec data_02107b6c;
void func_020ea508(void *, s32, s32, void (*)(void *), void (*)(void *));
void func_020494dc(void *);
void func_02049628(void *);
fx32 func_020ce1a4(fx32 a, fx32 b);

static inline void w56_vcpy(W56Vec *o, const W56Vec *a) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

#pragma thumb on
UnkStruct_02048f14 *func_02048f14(UnkStruct_02048f14 *o) {
    s32 i;
    func_020ea508(o->arr, 2, 0xcc, func_020494dc, func_02049628);
    o->f1a0 = 0;
    o->f1a4 = 0;
    w56_vcpy(&o->f1a8, &data_02107b84);
    w56_vcpy(&o->f1b4, &data_02107b84);
    w56_vcpy(&o->f1c0, &data_02107b84);
    w56_vcpy(&o->f1cc, &data_02107b84);
    o->f1d8 = func_020ce1a4(0x14000, 0x47);
    o->f1dc = 0;
    o->f1e0 = 0;
    o->f1e4 = 0;
    o->f1e8 = -0xa000;
    o->f1ec = 0xa000;
    o->f1f0 = 0xa000;
    w56_vcpy(&o->f1f4, &data_02107b6c);
    o->f0 = 0;
    for (i = 0; i < 2; i++) {
        o->f4[i] = 0;
    }
    return o;
}
#pragma thumb reset
