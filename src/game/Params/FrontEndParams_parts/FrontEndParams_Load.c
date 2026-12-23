// data: 0x021082f8-0x02108304
#include <nitro/types.h>
#include "base.h"

typedef struct NameHash NameHash;
typedef struct UnkGlob_0204ad64 UnkGlob_0204ad64;
typedef struct UnkRef_0204ad64 UnkRef_0204ad64;

struct NameHash {
    /* 000 */ u32 hash;
};

struct UnkGlob_0204ad64 {
    s32 f0;
    s32 f4;
    void *f8;
};

struct UnkRef_0204ad64 {
    s32 f0;
};

extern void *gResourceManager;
extern char data_02108304[];
extern char data_02108320[];
extern char data_02108334[];
extern char data_02108374[];
extern char data_021083bc[];
extern char data_021083cc[];

UnkGlob_0204ad64 sFrontEndParamFiles = {0, 0, data_02108304};

u32 NameHash_FromString(NameHash *h, const char *s);
void ResourceManager_LoadPackage(void *, NameHash, void *);
BOOL HostFile_IsAvailable(void);
void HostFile_Load(const char *, void *, s32 *, s32);
s32 ResourceManager_GetResource(void *, NameHash, NameHash);
void ParamFile_ctor(void *);
void ParamFile_Parse(void *);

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

static inline NameHash w671_mk(const char *s) {
    NameHash h;
    h.hash = NameHash_FromString(&h, s);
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
