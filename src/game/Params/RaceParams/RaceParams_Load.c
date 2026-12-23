// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x02106de4-0x02106de8
#include <nitro/types.h>
extern "C" {

typedef struct { u32 v; } Hash_0203228c;

typedef struct {
    void *ptr;
} Ref_0203228c;

typedef struct {
    s32 f0;
    u8 f4;
    u8 pad5[3];
    Ref_0203228c f8;
    u8 padc[0x24 - 0xc];
    Ref_0203228c f24;
} UnkStruct_0203228c;

extern char data_02106e04[];
extern char data_02106e10[];
extern char data_02106e4c[];
extern char data_02106e88[];
extern char data_02106e98[];
extern void *gResourceManager;
extern void *sPickupParamsData;
u32 NameHash_FromString(Hash_0203228c *h, const char *s);
void ResourceManager_LoadPackage(void *m, Hash_0203228c h, void *v);
BOOL HostFile_IsAvailable(void);
void HostFile_Load(const char *name, void *out, s32 *tmp, s32 a);
void *ResourceManager_GetResource(void *m, Hash_0203228c a, Hash_0203228c b);
void ParamFile_ctor(Ref_0203228c *r);
void ParamFile_Parse(Ref_0203228c *r);

}
#pragma thumb on

#pragma explicit_zero_data on
extern "C" void *sRacerParamsData = 0;
#pragma explicit_zero_data reset
#define DE4 (&sRacerParamsData)

static inline void Assign_0203228c(Ref_0203228c *r, void *v)
{
    ParamFile_ctor(r);
    r->ptr = v;
    ParamFile_Parse(r);
}

static inline Hash_0203228c MakeHashCopy_0203228c(Hash_0203228c *t, const char *s)
{
    Hash_0203228c r;
    r.v = t->v = NameHash_FromString(t, s);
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
    h1.v = NameHash_FromString(&h1, data_02106e04);
    ResourceManager_LoadPackage(gResourceManager, h1, DE4[2]);
    tmp = 0;
    DE4[0] = NULL;
    if (HostFile_IsAvailable()) {
        HostFile_Load(data_02106e10, DE4, &tmp, 0);
        HostFile_Load(data_02106e4c, &sPickupParamsData, &tmp, 0);
    } else {
        Hash_0203228c vb = MakeHashCopy_0203228c(&h2b, data_02106e88);
        h2a.v = NameHash_FromString(&h2a, data_02106e04);
        DE4[0] = ResourceManager_GetResource(gResourceManager, h2a, vb);
        Hash_0203228c vc = MakeHashCopy_0203228c(&h3b, data_02106e98);
        h3a.v = NameHash_FromString(&h3a, data_02106e04);
        DE4[1] = ResourceManager_GetResource(gResourceManager, h3a, vc);
    }
    Assign_0203228c(&p->f8, DE4[0]);
    Assign_0203228c(&p->f24, DE4[1]);
    p->f0 = 0;
    p->f4 = 0;
}

#pragma thumb reset
