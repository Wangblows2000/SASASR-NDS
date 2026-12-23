#include <nitro/types.h>

#pragma thumb on

extern u8 Sprite_vtable[];

typedef struct {
    void *vt;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    u8 f28;
    u8 f29;
    u8 f2a;
    u8 f2b;
    u8 f2c;
    u8 pad2d[3];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} UnkStruct_0203d228;

UnkStruct_0203d228 *Sprite_ctorBase(UnkStruct_0203d228 *p, s32 a, s32 b, s32 c) {
    p->vt = Sprite_vtable;
    p->f8 = b;
    p->f4 = a;
    p->f2c = 0;
    p->fc = c;
    p->f34 = -1;
    p->f38 = -1;
    p->f3c = -1;
    p->f18 = 0x1000;
    p->f1c = 0x1000;
    p->f28 = 1;
    p->f29 = 0;
    p->f2a = 0;
    p->f30 = 0;
    p->f10 = 0;
    p->f14 = 0;
    p->f20 = 0;
    p->f24 = 1;
    p->f2b = 0;
    return p;
}

#pragma thumb reset
