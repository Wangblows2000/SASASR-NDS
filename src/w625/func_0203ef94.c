// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0203ef94 {
    u32 v;
};

struct Pair_0203ef94 {
    u32 a;
    u32 b;
};

extern "C" {

extern void *data_021145cc;
extern char data_02108004[];
extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108038[];

u32 func_0203b000(Hash_0203ef94 *h, const char *s);
void func_02005810(void *m, Hash_0203ef94 h, char *name);
Pair_0203ef94 func_02005da4(void *m, Hash_0203ef94 a, Hash_0203ef94 b);
void *func_02005b18(void *m, Hash_0203ef94 a, Hash_0203ef94 b);
void *func_02038328(u32 size);
u8 *func_0203f5e0(Hash_0203ef94 k);
u8 *func_0203fa28(void *p, void *res, s32 c, s32 d, Hash_0203ef94 k);
void func_0203f570(u8 *p);
u8 *func_0203e3d8(Hash_0203ef94 k);
u8 *func_0203e820(void *p, void *res, s32 c, Hash_0203ef94 k);
void func_0203e368(u8 *p);
void *func_0203feb0(void *p, void *res);
u8 *func_0203d4f0(void *p, void *a, void *b, void *c, s32 d);
u8 *func_0203ef94(const char *name, Hash_0203ef94 h, s32 a2);

}

#pragma thumb on

static inline Hash_0203ef94 MakeHash_0203ef94(const char *s)
{
    Hash_0203ef94 h;
    h.v = func_0203b000(&h, s);
    return h;
}

static inline Hash_0203ef94 GetKey_0203ef94(const Hash_0203ef94 &h, Hash_0203ef94 n)
{
    Pair_0203ef94 p = func_02005da4(data_021145cc, h, n);
    Hash_0203ef94 k;
    k.v = p.b;
    return k;
}

static inline void *GetRes_0203ef94(const Hash_0203ef94 &h, Hash_0203ef94 n)
{
    return func_02005b18(data_021145cc, h, n);
}

/* The extra key copy only exists for this cache; it owns two dead stack words. */
static inline u8 *Find2_0203ef94(Hash_0203ef94 q)
{
    Hash_0203ef94 k;
    k = q;
    return func_0203e3d8(k);
}

static inline u8 *Load1_0203ef94(void *res, Hash_0203ef94 k, s32 a)
{
    u8 *o = func_0203f5e0(k);
    if (o == NULL) {
        o = (u8 *)func_02038328(0x6c);
        if (o != NULL) {
            o = func_0203fa28(o, res, a, 2, k);
        }
        func_0203f570(o);
    }
    return o;
}

static inline u8 *Load2_0203ef94(void *res, Hash_0203ef94 k, s32 a)
{
    u8 *o = Find2_0203ef94(k);
    if (o == NULL) {
        o = (u8 *)func_02038328(0x50);
        if (o != NULL) {
            o = func_0203e820(o, res, a, k);
        }
        func_0203e368(o);
    }
    return o;
}

static inline void *Load3_0203ef94(void *res)
{
    void *o = func_02038328(4);
    if (o != NULL) {
        o = func_0203feb0(o, res);
    }
    return o;
}

u8 *func_0203ef94(const char *name, Hash_0203ef94 h, s32 a2)
{
    char buf[0x100];
    char *d;
    const char *s;
    Hash_0203ef94 k1;
    u8 *o1;
    u8 *o2;
    void *o3;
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

    o1 = Load1_0203ef94(GetRes_0203ef94(h, MakeHash_0203ef94(data_0210800c)),
                        (k1 = GetKey_0203ef94(h, MakeHash_0203ef94(data_0210800c))), a2);
    o2 = Load2_0203ef94(GetRes_0203ef94(h, MakeHash_0203ef94(data_02108014)),
                        GetKey_0203ef94(h, MakeHash_0203ef94(data_02108014)), a2);
    o3 = Load3_0203ef94(GetRes_0203ef94(h, MakeHash_0203ef94(data_02108038)));

    o = (u8 *)func_02038328(0x34);
    if (o != NULL) {
        o = func_0203d4f0(o, o1, o2, o3, a2);
    }
    *(u32 *)(o + 0x30) = *(u32 *)(o1 + 0x64);
    *(u32 *)(o + 0x2c) = *(u32 *)(o2 + 0x48);
    *(u32 *)(o + 0x28) = h.v;
    return o;
}

#pragma thumb reset
