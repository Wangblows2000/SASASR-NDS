// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHash_020347d0 { u32 v; };

struct UnkObj_020347d0 {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_020347d0 {
    void *vtbl;
    u8 pad4[0x40 - 4];
    UnkObj_020347d0 *f40;
    u8 pad44[0x140 - 0x44];
    void *f140;
    void *f144;
    void *f148;
};

extern "C" {

extern u8 Trap_vtable[];
extern void *gAssetCache;
extern char data_021074a0[];
extern void *gResourceManager;

void AssetCache_Release(void *, void *);
u32 NameHash_FromString(UnkHash_020347d0 *h, const char *s);
void ResourceManager_UnloadPackage(void *, UnkHash_020347d0);
void Entity_dtorBase(UnkStruct_020347d0 *);
void _ZdlPv(void *);

UnkStruct_020347d0 *Trap_deletingDtor(UnkStruct_020347d0 *o)
{
    UnkHash_020347d0 h;
    o->vtbl = Trap_vtable;
    if (o->f40 != 0) {
        if (o->f140 != NULL) {
            AssetCache_Release(gAssetCache, o->f140);
        }
        if (o->f144 != NULL) {
            AssetCache_Release(gAssetCache, o->f144);
        }
        if (o->f148 != NULL) {
            AssetCache_Release(gAssetCache, o->f148);
        }
        if (o->f40 != 0) {
            o->f40->v1();
        }
        o->f40 = 0;
        h.v = NameHash_FromString(&h, data_021074a0);
        ResourceManager_UnloadPackage(gResourceManager, h);
    }
    Entity_dtorBase(o);
    _ZdlPv(o);
    return o;
}

}

#pragma thumb reset
