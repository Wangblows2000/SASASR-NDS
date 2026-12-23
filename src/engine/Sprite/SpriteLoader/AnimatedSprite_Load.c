// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0203ed9c {
    u32 v;
};

struct Pair_0203ed9c {
    u32 a;
    u32 b;
};

extern "C" {

extern void *gResourceManager;
extern char data_02108004[];
extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108020[];
extern char data_0210802c[];

u32 NameHash_FromString(Hash_0203ed9c *h, const char *s);
void ResourceManager_LoadPackage(void *m, Hash_0203ed9c h, char *name);
Pair_0203ed9c ResourceManager_GetFileId(void *m, Hash_0203ed9c a, Hash_0203ed9c b);
void *ResourceManager_GetResource(void *m, Hash_0203ed9c a, Hash_0203ed9c b);
void *_Znwm(u32 size);
u8 *PaletteInfoCache_Find(Hash_0203ed9c k);
u8 *PaletteInfo_ctor(void *p, void *res, s32 c, s32 d, Hash_0203ed9c k);
void PaletteInfoCache_Add(u8 *p);
u8 *CharInfoCache_Find(Hash_0203ed9c k);
u8 *CharInfo_ctor(void *p, void *res, s32 c, Hash_0203ed9c k);
void CharInfoCache_Add(u8 *p);
u8 *CellInfoCache_Find(Hash_0203ed9c k);
u8 *CellInfo_ctor(void *p, void *res, Hash_0203ed9c k);
void CellInfoCache_Add(u8 *p);
u32 ResourceManager_GetFileSize(void *m, Hash_0203ed9c a, Hash_0203ed9c b);
s32 ResourceManager_ReadResource(void *m, Hash_0203ed9c a, Hash_0203ed9c b, void *dst, u32 len, u32 flag);
void *_Znam(u32 size);
u8 *CellAnim_ctor(void *p, void *res, void *nod);
u8 *AnimatedSprite_ctor(void *p, void *nod, void *mat, void *tex, void *anm);
u8 *AnimatedSprite_Load(const char *name, Hash_0203ed9c h, s32 a2);

}

#pragma thumb on

static inline Hash_0203ed9c MakeHash_0203ed9c(const char *s)
{
    Hash_0203ed9c h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline Hash_0203ed9c GetKey_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n)
{
    Pair_0203ed9c p = ResourceManager_GetFileId(gResourceManager, h, n);
    Hash_0203ed9c k;
    k.v = p.b;
    return k;
}

static inline void *GetRes_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n)
{
    return ResourceManager_GetResource(gResourceManager, h, n);
}

/* The extra key copy only exists for this cache; it owns two dead stack words. */
static inline u8 *Find2_0203ed9c(Hash_0203ed9c q)
{
    Hash_0203ed9c k;
    k = q;
    return CharInfoCache_Find(k);
}

static inline u8 *Load1_0203ed9c(void *res, Hash_0203ed9c k, s32 a)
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

static inline u8 *Load2_0203ed9c(void *res, Hash_0203ed9c k, s32 a)
{
    u8 *o = Find2_0203ed9c(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x50);
        if (o != NULL) {
            o = CharInfo_ctor(o, res, a, k);
        }
        CharInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load3_0203ed9c(void *res, Hash_0203ed9c k)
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

static inline u32 GetSize_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n)
{
    return ResourceManager_GetFileSize(gResourceManager, h, n);
}

static inline void Read_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n, void *dst, u32 size)
{
    ResourceManager_ReadResource(gResourceManager, h, n, dst, size, 0);
}

/* Optional animation: the two keys are named locals (sizeKey takes the lower slot). */
static inline u8 *Load4_0203ed9c(const Hash_0203ed9c &h, u8 *nod)
{
    void *data;
    u32 size;
    Hash_0203ed9c sizeKey;
    Hash_0203ed9c dataKey;
    u8 *o;

    sizeKey.v = NameHash_FromString(&sizeKey, data_0210802c);
    size = GetSize_0203ed9c(h, sizeKey);
    if (size == 0) {
        return 0;
    }
    data = _Znam(size);
    dataKey.v = NameHash_FromString(&dataKey, data_0210802c);
    Read_0203ed9c(h, dataKey, data, size);
    o = (u8 *)_Znwm(0x64);
    if (o != NULL) {
        o = CellAnim_ctor(o, data, nod);
    }
    return o;
}

u8 *AnimatedSprite_Load(const char *name, Hash_0203ed9c h, s32 a2)
{
    char buf[0x100];
    char *d;
    const char *s;
    Hash_0203ed9c k1;
    u8 *o1;
    u8 *o2;
    u8 *o3;
    u8 *o4;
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

    o1 = Load1_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_0210800c)),
                        (k1 = GetKey_0203ed9c(h, MakeHash_0203ed9c(data_0210800c))), a2);
    o2 = Load2_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_02108014)),
                        GetKey_0203ed9c(h, MakeHash_0203ed9c(data_02108014)), a2);
    o3 = Load3_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_02108020)), h);
    o4 = Load4_0203ed9c(h, o3);

    o = (u8 *)_Znwm(0x4c);
    if (o != NULL) {
        o = AnimatedSprite_ctor(o, o3, o1, o2, o4);
    }
    *(u32 *)(o + 0x38) = *(u32 *)(o1 + 0x64);
    *(u32 *)(o + 0x3c) = *(u32 *)(o2 + 0x48);
    *(u32 *)(o + 0x34) = h.v;
    return o;
}

#pragma thumb reset
