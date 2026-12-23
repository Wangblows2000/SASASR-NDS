// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHash_0204966c { u32 v; };

struct UnkObj_0204966c {
    virtual void v0(); virtual void v1();
};

struct UnkVec_0204966c {
    s32 size;
    s32 cap;
    void **data;
};

struct UnkMgr_0204966c {
    UnkVec_0204966c a;
    UnkVec_0204966c b;
    s32 f18;
};

struct UnkStruct_0204966c {
    u8 pad0[0x9c];
    s32 f9c;
    s32 fa0;
    s32 fa4;
    UnkObj_0204966c *fa8;
    s32 fac;
    s32 fb0;
    void **fb4;
    UnkHash_0204966c fb8;
    s32 fbc;
    s32 fc0;
    u32 *fc4;
    s32 fc8;
};

extern "C" {

extern void *data_021145c4;
extern void *data_021145cc;
extern UnkMgr_0204966c *data_02118474;

void func_020051b0(void *, void *);
void func_020c6348(u32 *res);
void func_02005c60(void *, UnkHash_0204966c, s32);
BOOL func_02005ed0(void *, UnkHash_0204966c);
void func_02005aac(void *, UnkHash_0204966c);

void func_0204966c(UnkStruct_0204966c *o)
{
    s32 j;
    s32 idx;
    UnkMgr_0204966c *m;
    s32 i;
    for (i = 0; i < o->fac; i++) {
        if (o->fb4[i] != 0) {
            func_020051b0(data_021145c4, o->fb4[i]);
        }
    }
    o->fac = 0;
    if (o->fa8 != 0) {
        if (o->fa8 != 0) {
            if (o->fa8 != 0) {
                o->fa8->v1();
            }
            o->fa8 = 0;
        }
    }
    if (o->fbc > 0) {
        m = data_02118474;
        for (idx = m->a.size - 1; idx >= 0; idx--) {
            if (m->b.data[idx] == o) {
                m->a.size--;
                for (j = idx; j < m->a.size; j++) {
                    m->a.data[j] = m->a.data[j + 1];
                }
                m->b.size--;
                for (j = idx; j < m->b.size; j++) {
                    m->b.data[j] = m->b.data[j + 1];
                }
                m->f18--;
            }
        }
    }
    if (o->fc4 != 0) {
        func_020c6348(o->fc4);
        o->fc4 = 0;
        func_02005c60(data_021145cc, o->fb8, o->fc8);
        o->fc8 = -1;
    }
    o->f9c = -1;
    o->fa4 = -1;
    if (func_02005ed0(data_021145cc, o->fb8)) {
        func_02005aac(data_021145cc, o->fb8);
    }
    o->fb8.v = -1;
}

}

#pragma thumb reset
