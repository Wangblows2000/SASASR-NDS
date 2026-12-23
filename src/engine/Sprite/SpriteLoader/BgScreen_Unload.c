// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkId_0203f258 { u32 v; };

extern "C" u32 NameHash_FromString(UnkId_0203f258 *h, const char *s);

struct UnkObj_0203f258 {
    u8 pad0[0x28];
    UnkId_0203f258 f28;
    u32 f2c;
    u32 f30;
};

extern "C" {

extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108038[];
extern void *gResourceManager;

BOOL ResourceManager_ReleaseResource(void *, UnkId_0203f258, UnkId_0203f258);
void ResourceManager_UnloadPackage(void *, u32);
void PaletteInfoCache_Delete(u32);
void CharInfoCache_Delete(u32);
void BgScreen_UnloadVram(UnkObj_0203f258 *);
void BgScreen_dtor(UnkObj_0203f258 *);
void _ZdlPv(void *);

static inline BOOL Has(u32 idv, const char *name) {
    UnkId_0203f258 h;
    UnkId_0203f258 id;
    id.v = idv;
    h.v = NameHash_FromString(&h, name);
    return ResourceManager_ReleaseResource(gResourceManager, id, h);
}

void BgScreen_Unload(UnkObj_0203f258 *o) {
    if (o != NULL) {
        u32 id = o->f28.v;
        BgScreen_UnloadVram(o);
        if (!Has(id, data_0210800c)) {
            PaletteInfoCache_Delete(o->f30);
        }
        if (!Has(id, data_02108014)) {
            CharInfoCache_Delete(o->f2c);
        }
        Has(id, data_02108038);
        ResourceManager_UnloadPackage(gResourceManager, id);
        if (o != NULL) {
            BgScreen_dtor(o);
            _ZdlPv(o);
        }
    }
}

}

#pragma thumb reset
