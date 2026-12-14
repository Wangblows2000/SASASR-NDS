// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct UnkNode_02043be4 {
    u32 next[4];
    u16 f10;
} UnkNode_02043be4;

typedef struct {
    u16 f0;
    u16 type;
    u32 f4;
    u32 f8;
} UnkMsg_02043be4;

struct UnkMgr_02043be4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(const void *p, s32 flag);
    void *f4;
    void *f8;
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 f3194[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac;
    u8 f31ad;
    u8 pad31ae;
    u8 f31af;
    u8 f31b0;
    u8 pad31b1[4];
    u8 f31b5;
    u8 f31b6;
    u8 pad31b7[0x3320 - 0x31b7];
    void *f3320[8];
    u32 f3340;
    u32 f3344;
    u8 pad3348[0x3360 - 0x3348];
    UnkNode_02043be4 *f3360[8];
};

extern "C" {
extern u8 data_021081c4;
extern u8 data_02117838;
extern u32 data_0210817c;
extern u8 data_021081d0;
BOOL func_0204435c(UnkMgr_02043be4 *o);
void func_02044524(UnkMgr_02043be4 *o);
void func_020452e8(UnkMgr_02043be4 *o);
void func_0208f034(void);
void func_02040444(u32 q, s32 v);
void func_0204483c(UnkMgr_02043be4 *o);
void func_02092380(s32 a, void *b, void *c);
void func_02092444(s32 a, void *b, u32 c);
s32 func_020913b4(s32 a, u32 b, u32 c, u32 d, void *e, u32 f, void *g, u32 h, void *i, u32 j, void *k, u32 l, u32 m);
BOOL func_02044088(UnkMgr_02043be4 *o);
void func_02044104(UnkMgr_02043be4 *o);
void func_02044950(UnkMgr_02043be4 *o, const void *p);
void func_02044a8c(UnkMgr_02043be4 *o, const void *p);
s32 func_02091548(s32 a, u32 b, void *c, u32 d, void *e, u32 f, void *g, u32 h, u32 i);
s32 func_020912cc(s32 a, void *b, u32 c, void *d, u32 e, void *f, u32 g);
void func_020d6ec8(u32 ms);
void func_02091088(void);
s32 func_02092580(s32 a, void *cb, s32 c);
void func_020916c4(void);
BOOL func_02041f64(void *g);
u32 func_02041f94(void *g);
u32 func_02041f9c(void *g);
void func_020421b8(void *g);
void func_02042138(void *g, u8 idx);
void func_02043748(void *p, UnkNode_02043be4 *n);
void func_020436c4(void *heap, void *p);
void func_020448f8(void);
void func_02044924(void);
void func_02044928(void);
void func_0204494c(void);
void func_02044b30(void);
void func_02044ba4(void);
void func_02044b5c(void);
void func_02044b80(void);
void func_02044be8(void);
void func_02043be4(UnkMgr_02043be4 *o, const UnkMsg_02043be4 *m);
}

#pragma thumb on

static inline void Poll(UnkMgr_02043be4 *o)
{
    if (func_02044088(o)) {
        func_02044104(o);
    }
}

void func_02043be4(UnkMgr_02043be4 *o, const UnkMsg_02043be4 *m)
{
    u32 n;
    u32 idx;
    u32 bit;

    switch (m->type) {
    case 0:
        if (o->f31b6 == 0 && func_0204435c(o)) {
            func_02044524(o);
        }
        break;
    case 2:
        if (o->f31b6 == 0) {
            func_020452e8(o);
        }
        break;
    case 3:
        if (o->f31b6 == 0) {
            func_0208f034();
            o->f31b5 = 0;
            func_02040444(o->fc, 3);
        }
        break;
    case 1:
        func_0204483c(o);
        break;
    case 4:
        if (o->f31b6 == 0) {
            o->f31a8 = 3;
            func_02092380(0, &data_021081c4, &data_02117838);
            func_02092444(0, &data_021081d0, data_0210817c);
            if (func_020913b4(2, m->f8, ((const u8 *)m)[7], ((const u8 *)m)[4], func_020448f8, 0, func_02044924, 0,
                              func_02044928, 0, func_0204494c, 0, 0) == 0) {
                Poll(o);
            } else {
                o->f10 = 6;
            }
        }
        break;
    case 5:
        if (o->f31b6 == 0) {
            func_02044950(o, &m->f4);
        }
        break;
    case 6:
        if (o->f31b6 == 0) {
            func_02044a8c(o, &m->f4);
        }
        break;
    case 7:
        if (o->f31b6 == 0) {
            o->f31a8 = 5;
            n = m->f4;
            o->f3344 = n;
            o->f10 = 6;
            if (func_02091548(2, n, func_02044b30, 0, func_02044924, 0, func_0204494c, 0, 0) == 0) {
                o->f10 = 4;
                Poll(o);
            }
            o->f31b0 = 0;
            Poll(o);
        }
        break;
    case 8:
        if (o->f31b6 == 0 && o->v3() == 0 && o->f31af == 0) {
            o->f31ad = 0;
            o->f31af = 1;
            if (func_020912cc(0, func_02044b5c, 0, func_02044b80, 0, func_02044ba4, 0) == 0) {
                Poll(o);
                o->f31af = 0;
            } else {
                while (o->f31ad == 0) {
                    func_020d6ec8(0x10);
                    func_02091088();
                    Poll(o);
                    if (o->f31b6 != 0) {
                        break;
                    }
                }
                o->f31af = 0;
            }
            func_02040444(o->fc, 0xc);
        }
        break;
    case 9:
        if (o->f31b6 == 0) {
            o->f31b0 = 1;
            n = 10;
            while (func_02092580(1, func_02044be8, 0) == 0 && n-- != 0) {
                func_020d6ec8(100);
            }
        }
        break;
    case 10:
        if (o->f31b6 == 0) {
            o->f31b0 = 0;
            n = 10;
            while (func_02092580(0, func_02044be8, 0) == 0 && n-- != 0) {
                func_020d6ec8(100);
            }
        }
        break;
    case 11:
        if (o->f31b6 == 0) {
            func_020916c4();
            if (func_02041f64(o->f4)) {
                idx = func_02041f94(o->f4);
                bit = 1 << idx;
                o->f3340 &= ~bit;
                if (func_02041f9c(o->f4) & bit) {
                    if (func_02041f64(o->f4) && func_02041f94(o->f4) == idx) {
                        func_020421b8(o->f4);
                    } else {
                        UnkNode_02043be4 *p;
                        u8 i8;
                        func_02042138(o->f4, idx);
                        i8 = idx;
                        p = o->f3360[i8];
                        if (p != 0) {
                            do {
                                o->f3360[i8] = (UnkNode_02043be4 *)p->next[i8];
                                p->f10 &= ~(1 << i8);
                                if (*(volatile u16 *)&p->f10 == 0) {
                                    func_02043748(o->f3194, p);
                                }
                                p = o->f3360[i8];
                            } while (p != 0);
                        }
                        func_020436c4(o->f8, o->f3320[idx]);
                        o->f3320[idx] = 0;
                    }
                }
            }
            o->f10 = 4;
            o->f31b0 = 1;
        }
        break;
    case 12:
        if (o->f31b6 == 0) {
            o->v7(&m->f4, 1);
        }
        break;
    case 13:
        if (o->f31b6 == 0) {
            o->v7(&m->f4, 0);
        }
        break;
    case 14:
        if (o->f31b6 == 0) {
            o->v7(&m->f4, 1);
        }
        break;
    }
}

#pragma thumb reset
