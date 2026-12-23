#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204ae44;
typedef struct { void *f0; void *f4; } UnkStruct_0204ae44;
extern UnkStruct_0204ae44 sFrontEndParamFiles;
extern char data_021083bc[];
extern char data_02108320[];
extern char data_021083cc[];
extern void *gResourceManager;
BOOL HostFile_IsAvailable(void);
void _ZdaPv(void *);
u32 NameHash_FromString(UnkHash_0204ae44 *h, const char *s);
void ResourceManager_ReleaseResource(void *, UnkHash_0204ae44, UnkHash_0204ae44);
void ResourceManager_UnloadPackage(void *, UnkHash_0204ae44);
static inline UnkHash_0204ae44 MakeHash_0204ae44(const char *s) {
    UnkHash_0204ae44 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}
void FrontEndParams_Unload(void) {
    if (HostFile_IsAvailable()) {
        _ZdaPv(sFrontEndParamFiles.f4);
        _ZdaPv(sFrontEndParamFiles.f0);
    } else {
        ResourceManager_ReleaseResource(gResourceManager, MakeHash_0204ae44(data_02108320), MakeHash_0204ae44(data_021083bc));
        ResourceManager_ReleaseResource(gResourceManager, MakeHash_0204ae44(data_02108320), MakeHash_0204ae44(data_021083cc));
    }
    ResourceManager_UnloadPackage(gResourceManager, MakeHash_0204ae44(data_02108320));
}
#pragma thumb reset
