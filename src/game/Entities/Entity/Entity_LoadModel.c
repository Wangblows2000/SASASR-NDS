#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

typedef struct {
    u8 pad0[0x20];
    void *f20;
    void *f24;
    void *f28;
} UnkObj_0200efb4;

typedef struct {
    void *vt;
    u8 f4[0xc];
    u8 f10[0x24];
    u8 f34[0xc];
    UnkObj_0200efb4 *f40;
} UnkStruct_0200efb4;

void Entity_CreateModel(UnkStruct_0200efb4 *p, UnkHash h, s32 b, UnkObj_0200efb4 **out, s32 c);

void Entity_LoadModel(UnkStruct_0200efb4 *p, UnkHash h, s32 b, s32 c) {
    Entity_CreateModel(p, h, b, &p->f40, c);
    p->f40->f20 = p->f4;
    p->f40->f24 = p->f10;
    p->f40->f28 = p->f34;
}

#pragma thumb reset
