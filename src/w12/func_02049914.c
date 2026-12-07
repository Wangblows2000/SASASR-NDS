#include <w12/sndent.h>

#pragma thumb on

extern u32 data_021145c4;
void func_020051b0(u32, UnkStruct_sndent_e *);

void func_02049914(UnkStruct_sndent *o, const char *name) {
    UnkStruct_Handle4 h;
    u32 key;
    s32 i;
    if (o->fa8 != NULL) {
        h.v = func_0203b000(&h, name);
        key = o->fb8.v + h.v;
        for (i = 0; i < o->fac; i++) {
            UnkStruct_sndent_e *e = o->fb4[i];
            if (e->f4 == key) {
                if (e != NULL) {
                    func_020051b0(data_021145c4, e);
                }
                if (--o->fac != 0) {
                    o->fb4[i] = o->fb4[o->fac];
                }
            }
        }
    }
}

#pragma thumb reset
