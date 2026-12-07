#include <nitro/types.h>

typedef struct {
    u8 pad0[0x84];
    u16 f84;
    u16 f86;
    s16 f88;
} UnkStruct_02058ebc;

void func_02058f9c(UnkStruct_02058ebc *o, s32 a);

#pragma thumb on
s32 func_02058ebc(UnkStruct_02058ebc *o, s32 a) {
    u16 cur = o->f84;
    u16 tgt = o->f86;
    if (tgt != cur) {
        s16 step = o->f88;
        s32 nv = cur + step;
        if (step != 0) {
            if (step > 0) {
                if (nv >= tgt) {
                    nv = tgt;
                    o->f88 = 0;
                }
            } else {
                if (nv <= tgt) {
                    nv = tgt;
                    o->f88 = 0;
                }
            }
        }
        o->f84 = nv;
    }
    func_02058f9c(o, a);
    return 0;
}
#pragma thumb reset
