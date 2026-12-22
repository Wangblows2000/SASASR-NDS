// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkStruct_020159d0;
struct UnkPool_020159d0;

extern "C" {
extern u8 data_0210411c[];
extern u8 data_021040f8[];
extern void *data_021145d4;
void *func_020e12e0(void *d, s32 c, u32 n);
void func_020d5174(void *dst, s32 v, u32 n);
void *func_02038328(u32 size);
void *func_02006384(void *mgr, UnkPool_020159d0 *pool);
void func_020069f8(void *mgr);
void func_02015f1c(UnkStruct_020159d0 *p);
}

#pragma thumb on
#pragma opt_common_subs off

struct UnkItem_020159d0 {
    u8 d[0x60];
    void init() { func_020e12e0(this, 0, 0x60); }
};

struct UnkItemPair_020159d0 {
    UnkItem_020159d0 a;
    UnkItem_020159d0 b;
    void init() { a.init(); b.init(); }
};

struct UnkSub10_020159d0 {
    u8 hdr[0x48];
    UnkItemPair_020159d0 items;
    void init() { ((UnkItemPair_020159d0 *)((u32)&items))->init(); }
};

struct UnkPool_020159d0 {
    void *vt;
    void *buf;
    u32 size;
    u8 fc;
    UnkPool_020159d0(void *b, u32 n) { vt = data_021040f8; buf = b; size = n; fc = 0; }
    void *operator new(unsigned long n) { return func_02038328(n); }
};

struct UnkObj1488_020159d0 {
    void *vt;
    void *f4;
    void init() { UnkObj1488_020159d0 *t = this; t->vt = data_0210411c; t->f4 = 0; }
};

struct UnkSub5ac_020159d0 {
    u16 f0;
    u8 pad2[0x18 - 2];
    s32 f18;
    s32 f1c;
    void init() { f0 = 0; f18 = 0; f1c = 0; }
};

struct UnkStruct_020159d0 {
    s32 f0;
    UnkPool_020159d0 *f4;
    UnkPool_020159d0 *f8;
    UnkPool_020159d0 *fc;
    UnkSub10_020159d0 s10;      /* 0x10 */
    u8 f118[0x26c - 0x118];     /* 0x118 */
    u8 f26c[0x5ac - 0x26c];
    UnkSub5ac_020159d0 s5ac;
    u8 pad5cc[0xc08 - 0x5cc];
    u8 fc08[0x1410 - 0xc08];
    u8 f1410;
    u8 pad1411[3];
    void *f1414;
    void *f1418[3];
    void *f1424[24];
    u8 f1484;
    u8 f1485;
    u8 pad1486[2];
    UnkObj1488_020159d0 s1488;
};

extern "C" UnkStruct_020159d0 *func_020159d0(UnkStruct_020159d0 *p, u8 arg) {
    u32 i;
    ((UnkSub10_020159d0 *)((u32)&p->s10))->init();
    p->s5ac.init();
    p->s1488.init();
    func_02015f1c(p);
    p->f0 = 0;
    p->f1410 = arg;
    func_020d5174(&p->s10, 0, 0x48);
    p->f4 = new UnkPool_020159d0(&p->s10, 0x108);
    p->f8 = new UnkPool_020159d0(p->f118, 0x9b4);
    p->fc = new UnkPool_020159d0(p->fc08, 0x802);
    p->f1414 = func_02006384(data_021145d4, p->f4);
    for (i = 0; i < 3; i++) {
        p->f1418[i] = func_02006384(data_021145d4, p->f8);
    }
    for (i = 0; i < 24; i++) {
        p->f1424[i] = func_02006384(data_021145d4, p->fc);
    }
    func_020069f8(data_021145d4);
    p->f1484 = 0;
    p->f1485 = 0;
    p->s1488.f4 = p->f26c;
    return p;
}

#pragma opt_common_subs reset
#pragma thumb reset
