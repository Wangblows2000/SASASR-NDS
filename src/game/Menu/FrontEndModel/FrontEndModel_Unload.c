// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHash_0204966c { u32 v; };

struct UnkObj_0204966c {
    virtual void v0(); virtual void v1();
};

struct UnkVec_0204966c {
    s32 size;
    s32 cap;
    void **data;
};

struct UnkMgr_0204966c {
    UnkVec_0204966c a;
    UnkVec_0204966c b;
    s32 f18;
};

struct UnkStruct_0204966c {
    u8 pad0[0x9c];
    s32 f9c;
    s32 fa0;
    s32 fa4;
    UnkObj_0204966c *fa8;
    s32 fac;
    s32 fb0;
    void **fb4;
    UnkHash_0204966c fb8;
    s32 fbc;
    s32 fc0;
    u32 *fc4;
    s32 fc8;
};

extern "C" {

extern void *gAssetCache;
extern void *gResourceManager;
extern UnkMgr_0204966c *gTextureSetupQueue;

void AssetCache_Release(void *, void *);
void NNS_G3dResDefaultRelease(u32 *res);
void ResourceManager_ReleaseResource(void *, UnkHash_0204966c, s32);
BOOL ResourceManager_IsPackageLoaded(void *, UnkHash_0204966c);
void ResourceManager_UnloadPackage(void *, UnkHash_0204966c);

void FrontEndModel_Unload(UnkStruct_0204966c *o)
{
    s32 j;
    s32 idx;
    UnkMgr_0204966c *m;
    s32 i;
    for (i = 0; i < o->fac; i++) {
        if (o->fb4[i] != 0) {
            AssetCache_Release(gAssetCache, o->fb4[i]);
        }
    }
    o->fac = 0;
    if (o->fa8 != 0) {
        if (o->fa8 != 0) {
            if (o->fa8 != 0) {
                o->fa8->v1();
            }
            o->fa8 = 0;
        }
    }
    if (o->fbc > 0) {
        m = gTextureSetupQueue;
        for (idx = m->a.size - 1; idx >= 0; idx--) {
            if (m->b.data[idx] == o) {
                m->a.size--;
                for (j = idx; j < m->a.size; j++) {
                    m->a.data[j] = m->a.data[j + 1];
                }
                m->b.size--;
                for (j = idx; j < m->b.size; j++) {
                    m->b.data[j] = m->b.data[j + 1];
                }
                m->f18--;
            }
        }
    }
    if (o->fc4 != 0) {
        NNS_G3dResDefaultRelease(o->fc4);
        o->fc4 = 0;
        ResourceManager_ReleaseResource(gResourceManager, o->fb8, o->fc8);
        o->fc8 = -1;
    }
    o->f9c = -1;
    o->fa4 = -1;
    if (ResourceManager_IsPackageLoaded(gResourceManager, o->fb8)) {
        ResourceManager_UnloadPackage(gResourceManager, o->fb8);
    }
    o->fb8.v = -1;
}

}

#pragma thumb reset
