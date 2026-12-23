#include <w12/sndent.h>

#pragma thumb on

void Model_CreateAnimPlayer(UnkStruct_sndent_sub *);
UnkStruct_sndent_e *ModelAnim_Load(UnkStruct_Handle4, UnkStruct_Handle4, UnkStruct_Handle4, u32);

void FrontEndModel_LoadAnim(UnkStruct_sndent *o, const char *name) {
    UnkStruct_Handle4 h;
    UnkStruct_Handle4 none;
    UnkStruct_sndent_e *e;
    if (o->fa8 != NULL) {
        if (o->fa8->f10 == NULL) {
            Model_CreateAnimPlayer(o->fa8);
        }
        if (o->fac < o->fb0) {
            none.v = -1;
            h.v = NameHash_FromString(&h, name);
            e = ModelAnim_Load(o->fb8, h, none, 1);
            {
                s32 n = ++o->fac;
                s32 idx = n - 1;
                o->fb4[idx] = e;
            }
        }
    }
}

#pragma thumb reset
