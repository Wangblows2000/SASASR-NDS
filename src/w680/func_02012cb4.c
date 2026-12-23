// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02012cb4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02012cb4 {
    u8 pad0[8];
    Sub_02012cb4 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
};

struct Save_02012cb4 {
    u8 f0[6];
    u8 f6[0x37];
    u8 f3d[7];
    u8 f44[3];
    u8 f47[3];
    u8 f4a[3];
    u8 f4d[3];
    u8 f50[3];
    u8 f53[3];
    u8 f56[3];
    u8 pad59[0xf2 - 0x59];
    u8 ff2;
    u8 ff3;
    u8 ff4;
};

struct Flags_02012cb4 {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
};

extern "C" {
extern G_02012cb4 *data_027e0064;
extern Flags_02012cb4 data_0211498c;
void func_02012cb4(Save_02012cb4 *o);
}

static inline void Dirty_02012cb4(void)
{
    if (!data_027e0064->f1410) {
        data_027e0064->f8->Refresh();
    }
}

/* Same check, with the global's address as a separate expression: if all six
 * uses share one, the loop keeps 0x1410 in r7 instead of the address. */
static inline void DirtyAddr_02012cb4(void)
{
    G_02012cb4 *g = *(G_02012cb4 **)(u32)&data_027e0064;
    if (!g->f1410) {
        g->f8->Refresh();
    }
}

static inline void ClearBits_02012cb4(u8 *bits, u32 n)
{
    u32 i;
    u8 *p;
    i = 0;
    p = bits;
    for (; i < n; i++) {
        p[i >> 3] &= (u8)~(1 << (i & 7));
    }
}

static inline void SetBits_02012cb4(u8 *bits, s32 n)
{
    s32 i;
    u8 *p;
    i = 0;
    p = bits;
    for (; i < n; i++) {
        p[(u32)i >> 3] |= (u8)(1 << (i & 7));
    }
}

static inline void Clear3_02012cb4(u8 *b)
{
    u8 *p = b;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}

static inline void SetBit_02012cb4(u8 *bits, s32 i)
{
    bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
}

#pragma thumb on

void func_02012cb4(Save_02012cb4 *o)
{
    s32 k;
    u8 i;

    data_0211498c.f0 = 0;
    data_0211498c.f1 = 0;
    data_0211498c.f2 = 0;
    data_0211498c.f3 = 0;
    data_0211498c.f4 = 0;
    data_0211498c.f5 = 0;
    data_0211498c.f6 = 0;
    for (k = 0; k < 6; k++) {
        o->f0[k] = 0;
    }
    for (i = 0; i < 6; i++) {
        o->f0[i] = (o->f0[i] & ~0xfc) | 0x18;
        Dirty_02012cb4();
    }
    for (k = 0; k < 0x37; k++) {
        o->f6[k] = 0;
    }
    ClearBits_02012cb4(o->f3d, 0x32);
    ClearBits_02012cb4(o->f44, 0x14);
    ClearBits_02012cb4(o->f47, 0x18);
    ClearBits_02012cb4(o->f4a, 0x18);
    ClearBits_02012cb4(o->f4d, 0x14);
    ClearBits_02012cb4(o->f50, 0x18);
    o->f6[0] |= 1;
    DirtyAddr_02012cb4();
    o->f6[1] |= 1;
    DirtyAddr_02012cb4();
    o->f6[2] |= 1;
    DirtyAddr_02012cb4();
    o->f0[0] |= 1;
    DirtyAddr_02012cb4();
    SetBits_02012cb4(o->f44, 8);
    SetBit_02012cb4(o->f47, 0);
    SetBit_02012cb4(o->f47, 3);
    SetBit_02012cb4(o->f47, 6);
    SetBit_02012cb4(o->f47, 9);
    SetBit_02012cb4(o->f47, 12);
    SetBit_02012cb4(o->f47, 15);
    SetBit_02012cb4(o->f47, 18);
    SetBit_02012cb4(o->f47, 21);
    SetBit_02012cb4(o->f4a, 0);
    SetBit_02012cb4(o->f4a, 3);
    SetBit_02012cb4(o->f4a, 6);
    SetBit_02012cb4(o->f4a, 9);
    SetBit_02012cb4(o->f4a, 12);
    SetBit_02012cb4(o->f4a, 15);
    SetBit_02012cb4(o->f4a, 18);
    SetBit_02012cb4(o->f4a, 21);
    o->ff2 = 0;
    o->ff3 = 0;
    o->ff4 = 0;
    Clear3_02012cb4(o->f53);
    Clear3_02012cb4(o->f56);
    DirtyAddr_02012cb4();
}

#pragma thumb reset
