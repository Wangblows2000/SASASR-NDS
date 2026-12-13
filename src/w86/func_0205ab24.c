#include <nitro/types.h>

typedef struct {
    u8 pad0[0x73c];
    void *f73c;
    u8 pad740[0xd0];
    void *f810;
    void *f814;
    s32 f818;
    s32 f81c;
    s32 f820;
    s32 f824;
    s32 f828;
    s32 f82c;
    s32 f830;
    s32 f834;
    u8 f838;
    u8 f839;
    u8 f83a;
    u8 f83b;
    u8 pad83c[0x90];
    s32 f8cc;
    s32 f8d0;
    s32 f8d4;
    u8 f8d8;
    u8 f8d9;
    u8 f8da;
    u8 pad8db;
    s32 f8dc;
    s32 f8e0;
    s32 f8e4;
    u8 f8e8;
    u8 pad8e9[3];
    s32 f8ec;
    s32 f8f0[4];
    s32 f900[4];
    u32 f910;
    s32 f914;
    s32 f918;
} UnkStruct_0205ab24;

typedef struct {
    s32 f0[4];
    s32 f10[4];
    s32 f20;
    u8 f24;
} UnkEnt_0205ab24;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} UnkVal_0205ab24;

extern char data_02109e4c[];
extern char data_02109e54[];
extern char data_02109e60[];
extern char data_02109e70[];
extern char data_02109e80[];
extern char data_02109e8c[];
extern char data_02109e98[];
extern char data_02109ea4[];

s32 func_02059180(UnkStruct_0205ab24 *o);
const char *func_02056d8c(UnkStruct_0205ab24 *o, s32 depth);
s32 func_02057010(const char *a, const char *b);
void func_02058258(void *m, void *p);
void func_0205c33c(void *p, u16 a, u16 b);
void func_0205c374(void *p, s32 *a, s32 *b);
void func_0205c360(void *p, s32 *a, s32 *b);
void func_0205c34c(void *p, s32 *a, s32 *b);
void func_0205c388(void *p, s32 flags);
void func_0205c5c0(void *p, s32 type);
void *func_0205d2e0(void *p);
UnkEnt_0205ab24 *func_0205d2ec(void *p, s32 id);

#pragma thumb on
s32 func_0205ab24(UnkStruct_0205ab24 *o)
{
    s32 r;
    s32 flags;

    r = func_02059180(o);
    if (r != 0) {
        return r;
    }
    flags = 0;
    if (func_02057010(data_02109e4c, func_02056d8c(o, 0)) == 0) {
        if (func_02057010(data_02109e54, func_02056d8c(o, -1)) == 0) {
            func_02058258(o->f73c, o->f810);
            o->f810 = 0;
        }
    } else if (func_02057010(data_02109e60, func_02056d8c(o, 0)) == 0) {
        func_02058258(o->f73c, o->f814);
        o->f814 = 0;
    } else if (func_02057010(data_02109e70, func_02056d8c(o, 0)) == 0) {
        if (o->f810 != 0) {
            func_0205c33c(o->f810, o->f818, o->f828);
            if (o->f838) {
                flags |= 1;
            }
            {
                s32 b, a;
                a = o->f834;
                b = o->f824;
                func_0205c374(o->f810, &b, &a);
            }
            if (o->f83b) {
                flags |= 8;
            }
            {
                s32 b, a;
                a = o->f830;
                b = o->f820;
                func_0205c360(o->f810, &b, &a);
            }
            if (o->f83a) {
                flags |= 4;
            }
            {
                s32 b, a;
                a = o->f82c;
                b = o->f81c;
                func_0205c34c(o->f810, &b, &a);
            }
            if (o->f839) {
                flags |= 2;
            }
            func_0205c388(o->f810, flags);
        }
    } else if (func_02057010(data_02109e80, func_02056d8c(o, 0)) == 0) {
    } else if (func_02057010(data_02109e8c, func_02056d8c(o, 0)) == 0) {
        if (o->f814 != 0) {
            UnkVal_0205ab24 *v;
            func_0205c5c0(o->f814, o->f8cc);
            v = func_0205d2e0(o->f814);
            switch (o->f8cc) {
            case 5:
                v->f0 = o->f914;
                v->f4 = o->f918;
                break;
            case 1:
                ((u8 *)v)[8] = o->f8d8;
                v->f0 = o->f8d4;
                ((u8 *)v)[9] = o->f8d9;
                break;
            case 2:
                ((u8 *)v)[4] = o->f8da;
                break;
            case 0:
                v->f0 = o->f8dc;
                v->f4 = o->f8e0;
                v->f8 = o->f8e4;
                break;
            case 3:
            case 4:
                break;
            }
        }
    } else if (func_02057010(data_02109e98, func_02056d8c(o, 0)) == 0) {
        if (++o->f910 >= 4) {
            o->f910 = 3;
        }
    } else if (func_02057010(data_02109ea4, func_02056d8c(o, 0)) == 0) {
        if (o->f814 != 0) {
            UnkEnt_0205ab24 *e = func_0205d2ec(o->f814, o->f8d0);
            if (e != 0) {
                e->f24 = o->f8e8;
                e->f20 = o->f8ec;
                for (; flags < 4; flags++) {
                    e->f10[flags] = o->f900[flags];
                    e->f0[flags] = o->f8f0[flags];
                }
            }
        }
    }
    return 0;
}
#pragma thumb reset
