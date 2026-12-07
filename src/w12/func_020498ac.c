#include <w12/sndent.h>

#pragma thumb on

void func_02039598(UnkStruct_sndent_sub *);
UnkStruct_sndent_e *func_020030d0(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32);

void func_020498ac(UnkStruct_sndent *o, const char *name) {
    UnkStruct_Handle4 h;
    UnkStruct_Handle4 none;
    UnkStruct_sndent_e *e;
    if (o->fa8 != NULL) {
        if (o->fa8->f10 == NULL) {
            func_02039598(o->fa8);
        }
        if (o->fac < o->fb0) {
            none.v = -1;
            h.v = func_0203b000(&h, name);
            e = func_020030d0(o->fb8, h, none, 1);
            {
                s32 n = ++o->fac;
                s32 idx = n - 1;
                o->fb4[idx] = e;
            }
        }
    }
}

#pragma thumb reset
