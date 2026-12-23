#include <nitro/types.h>

#pragma thumb on

extern u8 EntityShadow_vtable[];

typedef struct {
    void *vt;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    u8 pad10[0x18];
    u8 f28[0x24];
    u16 f4c;
    u8 pad4e[2];
    s32 f50;
} UnkStruct_0203c468;

void MTX_Identity33_(void *);

UnkStruct_0203c468 *EntityShadow_ctor(UnkStruct_0203c468 *p) {
    p->f4 = 1;
    p->f8 = -1;
    p->fc = -1;
    p->fe = 0;
    p->vt = EntityShadow_vtable;
    p->ff = 1;
    p->f4c = 0x800;
    p->f50 = 0x1c;
    MTX_Identity33_(p->f28);
    return p;
}

#pragma thumb reset
