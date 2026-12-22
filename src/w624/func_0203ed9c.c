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

extern void *data_021145cc;
extern char data_02108004[];
extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108020[];
extern char data_0210802c[];

u32 func_0203b000(Hash_0203ed9c *h, const char *s);
void func_02005810(void *m, Hash_0203ed9c h, char *name);
Pair_0203ed9c func_02005da4(void *m, Hash_0203ed9c a, Hash_0203ed9c b);
void *func_02005b18(void *m, Hash_0203ed9c a, Hash_0203ed9c b);
void *func_02038328(u32 size);
u8 *func_0203f5e0(Hash_0203ed9c k);
u8 *func_0203fa28(void *p, void *res, s32 c, s32 d, Hash_0203ed9c k);
void func_0203f570(u8 *p);
u8 *func_0203e3d8(Hash_0203ed9c k);
u8 *func_0203e820(void *p, void *res, s32 c, Hash_0203ed9c k);
void func_0203e368(u8 *p);
u8 *func_0203def0(Hash_0203ed9c k);
u8 *func_0203e338(void *p, void *res, Hash_0203ed9c k);
void func_0203de74(u8 *p);
u32 func_02005e0c(void *m, Hash_0203ed9c a, Hash_0203ed9c b);
s32 func_02005cfc(void *m, Hash_0203ed9c a, Hash_0203ed9c b, void *dst, u32 len, u32 flag);
void *func_02038338(u32 size);
u8 *func_0203d4a8(void *p, void *res, void *nod);
u8 *func_0203dd74(void *p, void *nod, void *mat, void *tex, void *anm);
u8 *func_0203ed9c(const char *name, Hash_0203ed9c h, s32 a2);

}

#pragma thumb on

static inline Hash_0203ed9c MakeHash_0203ed9c(const char *s)
{
    Hash_0203ed9c h;
    h.v = func_0203b000(&h, s);
    return h;
}

static inline Hash_0203ed9c GetKey_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n)
{
    Pair_0203ed9c p = func_02005da4(data_021145cc, h, n);
    Hash_0203ed9c k;
    k.v = p.b;
    return k;
}

static inline void *GetRes_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n)
{
    return func_02005b18(data_021145cc, h, n);
}

/* The extra key copy only exists for this cache; it owns two dead stack words. */
static inline u8 *Find2_0203ed9c(Hash_0203ed9c q)
{
    Hash_0203ed9c k;
    k = q;
    return func_0203e3d8(k);
}

static inline u8 *Load1_0203ed9c(void *res, Hash_0203ed9c k, s32 a)
{
    u8 *o = func_0203f5e0(k);
    if (o == NULL) {
        o = (u8 *)func_02038328(0x6c);
        if (o != NULL) {
            o = func_0203fa28(o, res, a, 1, k);
        }
        func_0203f570(o);
    }
    return o;
}

static inline u8 *Load2_0203ed9c(void *res, Hash_0203ed9c k, s32 a)
{
    u8 *o = Find2_0203ed9c(k);
    if (o == NULL) {
        o = (u8 *)func_02038328(0x50);
        if (o != NULL) {
            o = func_0203e820(o, res, a, k);
        }
        func_0203e368(o);
    }
    return o;
}

static inline u8 *Load3_0203ed9c(void *res, Hash_0203ed9c k)
{
    u8 *o = func_0203def0(k);
    if (o == NULL) {
        o = (u8 *)func_02038328(0x18);
        if (o != NULL) {
            o = func_0203e338(o, res, k);
        }
        func_0203de74(o);
    }
    return o;
}

static inline u32 GetSize_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n)
{
    return func_02005e0c(data_021145cc, h, n);
}

static inline void Read_0203ed9c(const Hash_0203ed9c &h, Hash_0203ed9c n, void *dst, u32 size)
{
    func_02005cfc(data_021145cc, h, n, dst, size, 0);
}

/* Optional animation: the two keys are named locals (sizeKey takes the lower slot). */
static inline u8 *Load4_0203ed9c(const Hash_0203ed9c &h, u8 *nod)
{
    void *data;
    u32 size;
    Hash_0203ed9c sizeKey;
    Hash_0203ed9c dataKey;
    u8 *o;

    sizeKey.v = func_0203b000(&sizeKey, data_0210802c);
    size = GetSize_0203ed9c(h, sizeKey);
    if (size == 0) {
        return 0;
    }
    data = func_02038338(size);
    dataKey.v = func_0203b000(&dataKey, data_0210802c);
    Read_0203ed9c(h, dataKey, data, size);
    o = (u8 *)func_02038328(0x64);
    if (o != NULL) {
        o = func_0203d4a8(o, data, nod);
    }
    return o;
}

u8 *func_0203ed9c(const char *name, Hash_0203ed9c h, s32 a2)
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
    func_02005810(data_021145cc, h, buf);

    o1 = Load1_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_0210800c)),
                        (k1 = GetKey_0203ed9c(h, MakeHash_0203ed9c(data_0210800c))), a2);
    o2 = Load2_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_02108014)),
                        GetKey_0203ed9c(h, MakeHash_0203ed9c(data_02108014)), a2);
    o3 = Load3_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_02108020)), h);
    o4 = Load4_0203ed9c(h, o3);

    o = (u8 *)func_02038328(0x4c);
    if (o != NULL) {
        o = func_0203dd74(o, o3, o1, o2, o4);
    }
    *(u32 *)(o + 0x38) = *(u32 *)(o1 + 0x64);
    *(u32 *)(o + 0x3c) = *(u32 *)(o2 + 0x48);
    *(u32 *)(o + 0x34) = h.v;
    return o;
}

#pragma thumb reset
