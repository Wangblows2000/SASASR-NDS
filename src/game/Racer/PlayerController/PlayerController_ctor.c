#include <nitro/types.h>

typedef struct {
    void *vt;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} UnkObj_0201ad48;

extern u8 PlayerController_vtable[];

#pragma thumb on
#pragma opt_propagation off

void PlayerController_ctor(UnkObj_0201ad48 *o, u32 a)
{
    void *vt;
    o->f4 = a;
    o->f8 = 0;
    vt = PlayerController_vtable;
    o->fc = 0;
    o->f10 = 0;
    o->f14 = 0;
    o->f18 = 0;
    o->f1c = 0;
    o->vt = vt;
}

#pragma thumb reset
