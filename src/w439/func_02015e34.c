#include <nitro/types.h>
#include <w5/ent40.h>

typedef struct {
    u8 f0[0x30];
    u8 f30[0x18];
    u8 f48[3];
} UnkSub_02015e34;

typedef struct {
    u8 pad0[0x126];
    UnkSub_02015e34 f126;
} UnkG_02015e34;

void func_020e12e0(void *dst, s32 val, u32 size);

static inline void Clear(void *p, u8 v, u32 n)
{
    u8 *q;
    u32 c;
    q = (u8 *)p;
    c = n;
    do {
        *q++ = v;
    } while (--c != 0);
}

typedef struct {
    u8 pad0[0x118];
    u8 f118[2];
    u16 f11a;
    u8 f11c;
    u8 f11d;
    u8 f11e;
    u8 f11f;
    u8 f120;
    u8 f121;
    u8 f122;
    u8 f123;
    u8 f124;
    u8 pad125[0x174 - 0x125];
    u8 f174[0x26c - 0x174];
    UnkStruct_Ent40 f26c;
    u8 pad5cc[0x1411 - 0x5cc];
    u8 f1411;
    u8 f1412;
} UnkObj_02015e34;

extern UnkG_02015e34 *data_027e0064;

void func_020d50b8(u32 v, void *dst, u32 size);
void func_02012cb4(void *p);
void func_020751e4(UnkStruct_Ent40 *p);
u64 func_02075388(UnkStruct_Ent40 *p);
BOOL func_02074da8(UnkStruct_Ent40_e *e);
void func_02074e94(UnkStruct_Ent40_e *e);
void func_020752f4(UnkStruct_Ent40 *p);

#pragma thumb on
#pragma opt_propagation off

void func_02015e34(UnkObj_02015e34 *o)
{
    UnkG_02015e34 *g;
    UnkSub_02015e34 *s;
    u8 *t;
    u8 z;
    u32 i;

    z = 0;
    o->f1411 = z;
    o->f1412 = z;
    func_020d50b8(0, o->f118, 0x9b4);
    o->f11a = 2;
    func_02012cb4(o->f174);
    g = data_027e0064;
    s = &g->f126;
    func_020e12e0(s, 0, 0x30);
    Clear(s->f30, z, sizeof(s->f30));
    t = s->f48;
    t[0] = 0;
    t[1] = 0;
    t[2] = 0;
    o->f11d = 0;
    o->f11c = 1;
    o->f11e = 10;
    o->f11f = 10;
    o->f121 = 3;
    o->f120 = 6;
    o->f122 = 0;
    o->f123 = 1;
    o->f124 = 1;
    func_020751e4(&o->f26c);
    o->f26c.v = func_02075388(&o->f26c);
    i = 0;
    do {
        if (func_020751c8(&o->f26c.e[i]) && func_02074da8(&o->f26c.e[i])) {
            func_02074e94(&o->f26c.e[i]);
        }
    } while (++i < 0x40);
    func_020752f4(&o->f26c);
}

#pragma thumb reset
