#include <nitro/types.h>
#include "game/Params/FrontEndParams.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/HostFile.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Racer/Racer.h"

typedef struct UnkStruct_0204ae44 UnkStruct_0204ae44;

struct UnkStruct_0204ae44 { void *f0; void *f4; };

#pragma thumb on
void _ZdaPv(void *);
static inline NameHash MakeHash_0204ae44(const char *s) {
    NameHash h;
    h.hash = NameHash_FromString(&h, s);
    return h;
}
void FrontEndParams_Unload(void) {
    if (HostFile_IsAvailable()) {
        _ZdaPv((*(UnkStruct_0204ae44 *)&sFrontEndParamFiles).f4);
        _ZdaPv((*(UnkStruct_0204ae44 *)&sFrontEndParamFiles).f0);
    } else {
        ResourceManager_ReleaseResource(gResourceManager, MakeHash_0204ae44(data_02108320), MakeHash_0204ae44(data_021083bc));
        ResourceManager_ReleaseResource(gResourceManager, MakeHash_0204ae44(data_02108320), MakeHash_0204ae44(data_021083cc));
    }
    ResourceManager_UnloadPackage(gResourceManager, MakeHash_0204ae44(data_02108320));
}

s32 FrontEndParams_GetFile(s32 p0) {
    return p0;
}

s32 FrontEndParams_GetMissionFile(s32 p0) {
    return (s32)((u8 *)p0 + 0x1c);
}

#pragma thumb reset

