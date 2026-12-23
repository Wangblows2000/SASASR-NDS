// data: 0x021082f8-0x02108304
#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_0204ad64;

typedef struct {
    s32 f0;
    s32 f4;
    void *f8;
} UnkGlob_0204ad64;

extern void *gResourceManager;
extern char data_02108304[];
extern char data_02108320[];
extern char data_02108334[];
extern char data_02108374[];
extern char data_021083bc[];
extern char data_021083cc[];

UnkGlob_0204ad64 sFrontEndParamFiles = {0, 0, data_02108304};

u32 NameHash_FromString(UnkHash_0204ad64 *h, const char *s);
void ResourceManager_LoadPackage(void *, UnkHash_0204ad64, void *);
BOOL HostFile_IsAvailable(void);
void HostFile_Load(const char *, void *, s32 *, s32);
s32 ResourceManager_GetResource(void *, UnkHash_0204ad64, UnkHash_0204ad64);
void ParamFile_ctor(void *);
void ParamFile_Parse(void *);

typedef struct {
    s32 f0;
} UnkRef_0204ad64;

static inline void w671_ref_assign(UnkRef_0204ad64 *r, const UnkRef_0204ad64 *v) {
    s32 x = v->f0;
    ParamFile_ctor(r);
    r->f0 = x;
    ParamFile_Parse(r);
}

static inline void w671_ref_set(UnkRef_0204ad64 *r, s32 v) {
    UnkRef_0204ad64 t;
    t.f0 = v;
    w671_ref_assign(r, &t);
}

static inline UnkHash_0204ad64 w671_mk(const char *s) {
    UnkHash_0204ad64 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

#pragma thumb on
void FrontEndParams_Load(UnkRef_0204ad64 *o) {
    s32 z;
    ResourceManager_LoadPackage(gResourceManager, w671_mk(data_02108320), sFrontEndParamFiles.f8);
    z = 0;
    sFrontEndParamFiles.f4 = 0;
    if (HostFile_IsAvailable()) {
        HostFile_Load(data_02108334, &sFrontEndParamFiles.f4, &z, 0);
        HostFile_Load(data_02108374, &sFrontEndParamFiles, &z, 0);
    } else {
        sFrontEndParamFiles.f4 = ResourceManager_GetResource(gResourceManager, w671_mk(data_02108320), w671_mk(data_021083bc));
        sFrontEndParamFiles.f0 = ResourceManager_GetResource(gResourceManager, w671_mk(data_02108320), w671_mk(data_021083cc));
    }
    w671_ref_set(o, sFrontEndParamFiles.f4);
    w671_ref_set((UnkRef_0204ad64 *)((u8 *)o + 0x1c), sFrontEndParamFiles.f0);
}
#pragma thumb reset
