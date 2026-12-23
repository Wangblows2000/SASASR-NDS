// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0203ec04 {
    u32 v;
};

struct Pair_0203ec04 {
    u32 a;
    u32 b;
};

extern "C" {

extern void *gResourceManager;
extern char data_02108004[];
extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108020[];

u32 NameHash_FromString(Hash_0203ec04 *h, const char *s);
void ResourceManager_LoadPackage(void *m, Hash_0203ec04 h, char *name);
Pair_0203ec04 ResourceManager_GetFileId(void *m, Hash_0203ec04 a, Hash_0203ec04 b);
void *ResourceManager_GetResource(void *m, Hash_0203ec04 a, Hash_0203ec04 b);
void *_Znwm(u32 size);
u8 *PaletteInfoCache_Find(Hash_0203ec04 k);
u8 *PaletteInfo_ctor(void *p, void *res, s32 c, s32 d, Hash_0203ec04 k);
void PaletteInfoCache_Add(u8 *p);
u8 *CharInfoCache_Find(Hash_0203ec04 k);
u8 *CharInfo_ctor(void *p, void *res, s32 c, Hash_0203ec04 k);
void CharInfoCache_Add(u8 *p);
u8 *CellInfoCache_Find(Hash_0203ec04 k);
u8 *CellInfo_ctor(void *p, void *res, Hash_0203ec04 k);
void CellInfoCache_Add(u8 *p);
u8 *Sprite_ctor(void *p, void *a, void *b, void *c);
u8 *Sprite_Load(const char *name, Hash_0203ec04 h, s32 a2);

}

#pragma thumb on

static inline Hash_0203ec04 MakeHash_0203ec04(const char *s)
{
    Hash_0203ec04 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline Hash_0203ec04 GetKey_0203ec04(const Hash_0203ec04 &h, Hash_0203ec04 n)
{
    Pair_0203ec04 p = ResourceManager_GetFileId(gResourceManager, h, n);
    Hash_0203ec04 k;
    k.v = p.b;
    return k;
}

static inline void *GetRes_0203ec04(const Hash_0203ec04 &h, Hash_0203ec04 n)
{
    return ResourceManager_GetResource(gResourceManager, h, n);
}

/* The extra key copy only exists for this cache; it owns two dead stack words. */
static inline u8 *Find2_0203ec04(Hash_0203ec04 q)
{
    Hash_0203ec04 k;
    k = q;
    return CharInfoCache_Find(k);
}

static inline u8 *Load1_0203ec04(void *res, Hash_0203ec04 k, s32 a)
{
    u8 *o = PaletteInfoCache_Find(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x6c);
        if (o != NULL) {
            o = PaletteInfo_ctor(o, res, a, 1, k);
        }
        PaletteInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load2_0203ec04(void *res, Hash_0203ec04 k, s32 a)
{
    u8 *o = Find2_0203ec04(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x50);
        if (o != NULL) {
            o = CharInfo_ctor(o, res, a, k);
        }
        CharInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load3_0203ec04(void *res, Hash_0203ec04 k)
{
    u8 *o = CellInfoCache_Find(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x18);
        if (o != NULL) {
            o = CellInfo_ctor(o, res, k);
        }
        CellInfoCache_Add(o);
    }
    return o;
}

u8 *Sprite_Load(const char *name, Hash_0203ec04 h, s32 a2)
{
    char buf[0x100];
    char *d;
    const char *s;
    Hash_0203ec04 k1;
    u8 *o1;
    u8 *o2;
    u8 *o3;
    u8 *o;

    s = data_02108004;
    d = buf;
    while (*name) {
        *d++ = *name++;
    }
    while (*s) {
        *d++ = *s++;
    }
    *d = 0;
    ResourceManager_LoadPackage(gResourceManager, h, buf);

    o1 = Load1_0203ec04(GetRes_0203ec04(h, MakeHash_0203ec04(data_0210800c)),
                        (k1 = GetKey_0203ec04(h, MakeHash_0203ec04(data_0210800c))), a2);
    o2 = Load2_0203ec04(GetRes_0203ec04(h, MakeHash_0203ec04(data_02108014)),
                        GetKey_0203ec04(h, MakeHash_0203ec04(data_02108014)), a2);
    o3 = Load3_0203ec04(GetRes_0203ec04(h, MakeHash_0203ec04(data_02108020)), h);

    o = (u8 *)_Znwm(0x44);
    if (o != NULL) {
        o = Sprite_ctor(o, o3, o1, o2);
    }
    *(u32 *)(o + 0x34) = h.v;
    *(u32 *)(o + 0x38) = *(u32 *)(o1 + 0x64);
    *(u32 *)(o + 0x3c) = *(u32 *)(o2 + 0x48);
    *(u32 *)(o + 0x40) = *(u32 *)(o1 + 0x64);
    return o;
}

#pragma thumb reset
