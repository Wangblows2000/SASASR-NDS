#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204b54c;
typedef struct {
    void *f0;
    UnkHash_0204b54c f4;
    u8 pad8[8];
    UnkHash_0204b54c f10;
    u32 f14;
    UnkHash_0204b54c f18;
} UnkStruct_0204b54c;
extern UnkStruct_0204b54c sScriptManager;
extern void *gResourceManager;
extern UnkHash_0204b54c data_02118484;
extern UnkHash_0204b54c data_02118490;
extern UnkHash_0204b54c data_02118498;
u32 NameHash_FromString(UnkHash_0204b54c *h, const char *s);
BOOL ResourceManager_IsPackageLoaded(void *, UnkHash_0204b54c);
void ResourceManager_LoadPackage(void *, UnkHash_0204b54c, const char *);
void *ResourceManager_GetResource(void *, UnkHash_0204b54c, UnkHash_0204b54c);
BOOL ScriptLibrary_AddPackage(UnkHash_0204b54c *, void *);
BOOL ScriptManager_LoadPackage(const char *a, const char *b) {
    void *r;
    UnkHash_0204b54c h1;
    UnkHash_0204b54c h2;
    h1.v = NameHash_FromString(&h1, a);
    sScriptManager.f4 = h1;
    h2.v = NameHash_FromString(&h2, b);
    sScriptManager.f10 = h2;
    if (!ResourceManager_IsPackageLoaded(gResourceManager, data_02118484)) {
        ResourceManager_LoadPackage(gResourceManager, data_02118484, a);
    }
    r = ResourceManager_GetResource(gResourceManager, data_02118484, data_02118490);
    if (r == NULL) {
        return FALSE;
    }
    sScriptManager.f0 = r;
    return ScriptLibrary_AddPackage(&data_02118498, r);
}
#pragma thumb reset
