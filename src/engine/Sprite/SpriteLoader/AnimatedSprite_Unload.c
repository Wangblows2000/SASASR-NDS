// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkId_0203f1b8 { u32 v; };

extern "C" u32 NameHash_FromString(UnkId_0203f1b8 *h, const char *s);

struct UnkObj_0203f1b8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    u8 pad4[0x30];
    UnkId_0203f1b8 f34;
    u32 f38;
    u32 f3c;
};

extern "C" {

extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108020[];
extern void *gResourceManager;

BOOL ResourceManager_ReleaseResource(void *, UnkId_0203f1b8, UnkId_0203f1b8);
void ResourceManager_UnloadPackage(void *, u32);
void PaletteInfoCache_Delete(u32);
void CharInfoCache_Delete(u32);
void CellInfoCache_Delete(u32);

static inline BOOL Has(u32 idv, const char *name) {
    UnkId_0203f1b8 h;
    UnkId_0203f1b8 id;
    id.v = idv;
    h.v = NameHash_FromString(&h, name);
    return ResourceManager_ReleaseResource(gResourceManager, id, h);
}

void AnimatedSprite_Unload(UnkObj_0203f1b8 *o) {
    if (o != NULL) {
        u32 id;
        o->v3();
        id = o->f34.v;
        if (!Has(id, data_0210800c)) {
            PaletteInfoCache_Delete(o->f38);
        }
        if (!Has(id, data_02108014)) {
            CharInfoCache_Delete(o->f3c);
        }
        if (!Has(id, data_02108020)) {
            CellInfoCache_Delete(id);
        }
        ResourceManager_UnloadPackage(gResourceManager, id);
        if (o != NULL) {
            o->v1();
        }
    }
}

}

#pragma thumb reset
