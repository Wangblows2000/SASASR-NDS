// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkDev_02044524 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void *get(u32 i);
};

typedef struct {
    u8 pad0[0x28];
    UnkDev_02044524 *f28;
} UnkSys_02044524;

typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u16 data[0xc];
    u16 z;
} UnkInfo_02044524;

struct UnkMgr_02044524 {
    virtual void v0();
    u8 pad4[8];
    u32 fc;
    u32 f10;
    u8 pad14[0x31ac - 0x14];
    u8 f31ac;
    u8 f31ad;
    u8 pad31ae;
    u8 f31af;
    u8 pad31b0[3];
    u8 f31b3;
    u8 f31b4;
    u8 pad31b5;
    u8 f31b6;
    u8 f31b7;
    u32 f31b8;
    u8 pad31bc[0x3270 - 0x31bc];
    u32 f3270;
    u32 f3274;
    u32 f3278;
    u8 pad327c[0x3284 - 0x327c];
    u8 f3284[0x18];
    u16 f329c;
    u16 f329e[0x40];
    u8 pad331e[0x3370 - 0x331e];
    UnkSys_02044524 *f3370;
};

extern "C" {
extern u8 data_021081dc;
void func_02090e44(u32 a, u32 b, void *c, u32 d, u32 e, u32 f, u32 g);
s32 func_02091228(void *p, s32 a, void *cb, s32 b);
BOOL func_02044088(UnkMgr_02044524 *o);
void func_02044104(UnkMgr_02044524 *o);
void func_020d6ec8(u32 ms);
void func_02091088(void);
void func_020d5058(const void *src, void *dst, u32 n);
void func_0208f87c(void *p, u32 n);
void func_0208f950(void *cb, s32 a);
s32 func_020759d4(void);
void func_02040444(u32 q, s32 v);
s32 func_02073b30(void *pp, s32 a, s32 b, s32 c, void *x, s32 *cnt, s32 d);
BOOL func_02044214(UnkMgr_02044524 *o, s32 flag);
s32 func_020912cc(s32 a, void *b, u32 c, void *d, u32 e, void *f, u32 g);
s32 func_020751c8(void *p);
s32 func_0208f810(void *p, UnkInfo_02044524 *info, void *y);
void func_020447ec(void);
void func_0204480c(void);
void func_02044ba4(void);
void func_02044b5c(void);
void func_02044b80(void);
void func_02044524(UnkMgr_02044524 *o);
}

#pragma thumb on

static inline void Poll_02044524(UnkMgr_02044524 *o)
{
    if (func_02044088(o)) {
        func_02044104(o);
    }
}

void func_02044524(UnkMgr_02044524 *o)
{
    UnkInfo_02044524 info;
    s32 cnt;
    void *ptr;
    u32 y;
    u32 x;
    u32 i;

    o->f10 = 3;
    func_02090e44(o->f3270, 0x2d72, &data_021081dc, 0, 0, o->f3274, o->f3278);
    o->f31b4 = 1;
    o->f31ac = 0;
    o->f31b7 = 1;
    if (func_02091228(o->f3284, 0, func_020447ec, 0) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    while (o->f31ac == 0) {
        func_020d6ec8(0x10);
        func_02091088();
        Poll_02044524(o);
        if (o->f31b6 != 0) {
            break;
        }
    }
    if (o->f31b8 != 0) {
        func_02044104(o);
        o->f31b7 = 0;
        return;
    }
    if (o->f31b6 != 0) {
        return;
    }
    o->f31b3 = 1;
    o->f329c = 0xffff;
    if (*(volatile u16 *)&o->f329c != 0) {
        o->f329c = 0;
        if (*(volatile u8 *)&o->f31b3 != 0) {
            func_020d5058(o->f3284, info.data, 0x18);
            {
                u16 *d = info.data;
                d[0xc] = 0;
                func_0208f87c(d, 0x1a);
            }
        }
    }
    func_0208f950(func_0204480c, 0);
    if (func_020759d4() == 2) {
        func_02040444(o->fc, 4);
        o->f31b7 = 0;
        return;
    }
    ptr = o->f3284;
    if (func_02073b30(&ptr, 1, 0, 0, &x, &cnt, 0x80) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    if (func_02044214(o, 1) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    if (cnt > 0) {
        func_02040444(o->fc, 4);
        o->f31b7 = 0;
        return;
    }
    o->f31ad = 0;
    o->f31af = 1;
    if (func_020912cc(0, func_02044b5c, 0, func_02044b80, 0, func_02044ba4, 0) == 0) {
        Poll_02044524(o);
        o->f31af = 0;
    } else {
        while (o->f31ad == 0) {
            func_020d6ec8(0x10);
            func_02091088();
            Poll_02044524(o);
            if (o->f31b6 != 0) {
                break;
            }
        }
        o->f31af = 0;
    }
    if (o->f31b8 == 0) {
        o->f10 = 4;
        func_02040444(o->fc, 1);
    }
    o->f31b7 = 0;
    for (i = 0; i < 0x40; i++) {
        if (func_020751c8(o->f3370->f28->get(i)) != 0) {
            if (func_0208f810(o->f3370->f28->get(i), &info, &y) == 6) {
                o->f329e[i] = info.f18;
            } else {
                o->f329e[i] = 0;
            }
        }
    }
}

#pragma thumb reset
