// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02032380 {
    u32 v;
};

struct UnkStruct_02032380 {
    s32 f0;
    u8 f4;
};

extern "C" {
extern UnkStruct_02032380 *gRaceParams;
extern void *sRacerParamsData[];
extern char data_02106e88[];
extern char data_02106e04[];
extern char data_02106e98[];
extern void *gResourceManager;
u32 NameHash_FromString(Hash_02032380 *h, const char *s);
BOOL HostFile_IsAvailable(void);
void _ZdaPv(void *p);
void ResourceManager_ReleaseResource(void *a, Hash_02032380 b, Hash_02032380 c);
void ResourceManager_UnloadPackage(void *a, Hash_02032380 b);
}

#pragma thumb on

static inline Hash_02032380 MakeHashCopy_02032380(Hash_02032380 *t, const char *s)
{
    Hash_02032380 r;
    r.v = t->v = NameHash_FromString(t, s);
    return r;
}

extern "C" void RaceParams_Unload(void)
{
    Hash_02032380 h3;
    Hash_02032380 h2b;
    Hash_02032380 h2a;
    Hash_02032380 h1b;
    Hash_02032380 h1a;

    gRaceParams->f0 = 0;
    gRaceParams->f4 = 0;
    if (HostFile_IsAvailable()) {
        _ZdaPv(sRacerParamsData[0]);
        _ZdaPv(sRacerParamsData[1]);
    } else {
        Hash_02032380 v1 = MakeHashCopy_02032380(&h1b, data_02106e88);
        h1a.v = NameHash_FromString(&h1a, data_02106e04);
        ResourceManager_ReleaseResource(gResourceManager, h1a, v1);
        Hash_02032380 v2 = MakeHashCopy_02032380(&h2b, data_02106e98);
        h2a.v = NameHash_FromString(&h2a, data_02106e04);
        ResourceManager_ReleaseResource(gResourceManager, h2a, v2);
    }
    h3.v = NameHash_FromString(&h3, data_02106e04);
    ResourceManager_UnloadPackage(gResourceManager, h3);
}

#pragma thumb reset
