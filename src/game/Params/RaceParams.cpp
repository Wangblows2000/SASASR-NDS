// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Params/RaceParams.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/HostFile.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Items/Pickup.h"
#include "game/Racer/Racer.h"

typedef struct UnkStruct_02032380 UnkStruct_02032380;

struct UnkStruct_02032380 {
    s32 f0;
    u8 f4;
};

extern "C" void _ZdaPv(void *p);

#pragma thumb on

s32 RaceParams_GetRacerRoot(s32 p0) {
    return (s32)((u8 *)p0 + 0x8);
}

s32 RaceParams_GetPickupRoot(s32 p0) {
    return (s32)((u8 *)p0 + 0x24);
}

#pragma thumb reset

extern "C" {
}

#pragma thumb on

static inline NameHash MakeHashCopy_02032380(NameHash *t, const char *s)
{
    NameHash r;
    r.hash = t->hash = NameHash_FromString(t, (const s8 *)s);
    return r;
}

extern "C" void RaceParams_Unload(void)
{
    NameHash h3;
    NameHash h2b;
    NameHash h2a;
    NameHash h1b;
    NameHash h1a;

    (*(UnkStruct_02032380 * *)&gRaceParams)->f0 = 0;
    (*(UnkStruct_02032380 * *)&gRaceParams)->f4 = 0;
    if (HostFile_IsAvailable()) {
        _ZdaPv(((void * *)&sRacerParamsData)[0]);
        _ZdaPv(((void * *)&sRacerParamsData)[1]);
    } else {
        NameHash v1 = MakeHashCopy_02032380(&h1b, data_02106e88);
        h1a.hash = NameHash_FromString(&h1a, (const s8 *)data_02106e04);
        ResourceManager_ReleaseResource(gResourceManager, h1a, v1);
        NameHash v2 = MakeHashCopy_02032380(&h2b, data_02106e98);
        h2a.hash = NameHash_FromString(&h2a, (const s8 *)data_02106e04);
        ResourceManager_ReleaseResource(gResourceManager, h2a, v2);
    }
    h3.hash = NameHash_FromString(&h3, (const s8 *)data_02106e04);
    ResourceManager_UnloadPackage(gResourceManager, h3);
}

#pragma thumb reset

