// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

typedef struct UnkObj_0200e9a0 {
    void (**vt)(struct UnkObj_0200e9a0 *);
} UnkObj_0200e9a0;

typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0200e9a0 *f40;
} UnkStruct_0200e9a0;

extern u8 Collectible_vtable[];
extern char data_02103e48[];
extern void *gResourceManager;
extern u32 sCollectibleCount;

u32 NameHash_FromString(UnkHash *h, const char *s);
void ResourceManager_UnloadPackage(void *, UnkHash);
void Entity_dtorBase(void *);
void _ZdlPv(void *);

UnkStruct_0200e9a0 *Collectible_dtor(UnkStruct_0200e9a0 *p) {
    UnkHash h;
    p->vt = Collectible_vtable;
    if (p->f40 != NULL) {
        p->f40->vt[1](p->f40);
    }
    p->f40 = NULL;
    h.v = NameHash_FromString(&h, data_02103e48);
    ResourceManager_UnloadPackage(gResourceManager, h);
    sCollectibleCount = 0;
    Entity_dtorBase(p);

    return p;
}

#pragma thumb reset
