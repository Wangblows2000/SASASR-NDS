// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x02106de4-0x02106de8
#include <nitro/types.h>
#include "game/Params/RaceParams.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/HostFile.h"
#include "engine/Resource/ParamFile.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Racer/Racer.h"

typedef struct Hash_0203228c Hash_0203228c;

struct Hash_0203228c { u32 v; };

#pragma thumb on

#pragma explicit_zero_data on
extern "C" void *sRacerParamsData = 0;
#pragma explicit_zero_data reset
#define DE4 (&sRacerParamsData)

static inline void Assign_0203228c(Ref_0203228c *r, void *v)
{
    ParamFile_ctor((ParamFile *)r);
    r->ptr = v;
    ParamFile_Parse((W9KRoot_ParamFile_Parse *)r);
}

static inline Hash_0203228c MakeHashCopy_0203228c(Hash_0203228c *t, const char *s)
{
    Hash_0203228c r;
    r.v = t->v = NameHash_FromString(t, (const s8 *)s);
    return r;
}

extern "C" void RaceParams_Load(UnkStruct_0203228c *p)
{
    Hash_0203228c h3b;
    Hash_0203228c h3a;
    Hash_0203228c h2b;
    Hash_0203228c h2a;
    Hash_0203228c h1;
    s32 tmp;
    h1.v = NameHash_FromString(&h1, (const s8 *)data_02106e04);
    ((void (*)(void *, Hash_0203228c, void *))ResourceManager_LoadPackage)(gResourceManager, h1, DE4[2]);
    tmp = 0;
    DE4[0] = NULL;
    if (HostFile_IsAvailable()) {
        ((void (*)(const char *, void *, s32 *, s32))HostFile_Load)(data_02106e10, DE4, &tmp, 0);
        ((void (*)(const char *, void *, s32 *, s32))HostFile_Load)(data_02106e4c, &sPickupParamsData, &tmp, 0);
    } else {
        Hash_0203228c vb = MakeHashCopy_0203228c(&h2b, data_02106e88);
        h2a.v = NameHash_FromString(&h2a, (const s8 *)data_02106e04);
        DE4[0] = ((void * (*)(void *, Hash_0203228c, Hash_0203228c))ResourceManager_GetResource)(gResourceManager, h2a, vb);
        Hash_0203228c vc = MakeHashCopy_0203228c(&h3b, data_02106e98);
        h3a.v = NameHash_FromString(&h3a, (const s8 *)data_02106e04);
        DE4[1] = ((void * (*)(void *, Hash_0203228c, Hash_0203228c))ResourceManager_GetResource)(gResourceManager, h3a, vc);
    }
    Assign_0203228c(&p->f8, DE4[0]);
    Assign_0203228c(&p->f24, DE4[1]);
    p->f0 = 0;
    p->f4 = 0;
}

#pragma thumb reset
