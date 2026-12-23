#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
typedef struct UnkObj_02018d60 {
    void (**vt)(struct UnkObj_02018d60 *);
} UnkObj_02018d60;
typedef struct {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_02018d60 *f40;
} UnkStruct_02018d60;
typedef struct { u8 pad0[0xb18]; u32 fb18; } UnkStruct_027e0064;
extern u8 Pickup_vtable[];
extern u8 sPickupFrequency;
extern UnkStruct_027e0064 *gGameData;
extern char data_02104814[];
extern void *gResourceManager;
u32 NameHash_FromString(UnkHash *h, const char *s);
void ResourceManager_UnloadPackage(void *, UnkHash);
void Entity_dtorBase(void *);

#pragma thumb on
UnkStruct_02018d60 *Pickup_dtor(UnkStruct_02018d60 *p) {
    UnkHash h;
    p->vt = Pickup_vtable;
    sPickupFrequency = 0;
    if (gGameData->fb18 != 0) {
        if (p->f40 != NULL) {
            p->f40->vt[1](p->f40);
        }
        p->f40 = NULL;
        h.v = NameHash_FromString(&h, data_02104814);
        ResourceManager_UnloadPackage(gResourceManager, h);
    }
    Entity_dtorBase(p);
    return p;
}
#pragma thumb reset
