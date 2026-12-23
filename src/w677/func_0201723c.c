// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkHash_0201723c {
    u32 v;
};

struct UnkMdl_0201723c {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x18 - 0xf];
    s32 f18;
    u8 pad1c[0x2e - 0x1c];
    u8 f2e;
    u8 pad2f[0x40 - 0x2f];
    u8 f40;
    u8 f41;
    u8 pad42[2];
    s32 f44;
};

struct UnkVec_0201723c {
    fx32 x, y, z;
    UnkVec_0201723c() {}
    UnkVec_0201723c(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
};

struct UnkObj_0201723c {
    u8 pad0[0x34];
    UnkVec_0201723c f34;
    UnkMdl_0201723c *f40;
    u8 pad44[0x5c - 0x44];
    s32 f5c;
    s32 f60;
    s32 f64;
};

struct UnkMgr_0201723c {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c(UnkObj_0201723c *o);
};

struct UnkG_0201723c {
    u8 pad0[0x60];
    UnkMgr_0201723c *f60;
    u8 pad64[0x778 - 0x64];
    s32 f778;
};

extern "C" {
extern UnkG_0201723c *data_027e006c;
extern void *data_027e0188;
extern void *data_021145c4;
extern char data_02104264[];
extern char data_0210426c[];
extern char data_02104278[];
extern char data_02104284[];
extern char data_0210428c[];
extern char data_0210429c[];
extern char data_021042ac[];
extern char data_021042b4[];
extern char data_021042bc[];
extern char data_021042c4[];
u32 func_0203b000(UnkHash_0201723c *h, const char *s);
void *func_020383d0(UnkHash_0201723c h, const char *s, void *p, UnkHash_0201723c h2, u8 a, u8 b);
UnkMdl_0201723c *func_02039498(void **arr, s32 n);
void func_020051b0(void *a, void *b);
void func_0200ef58(UnkObj_0201723c *o);
void func_0200efb4(UnkObj_0201723c *o, UnkHash_0201723c h, const char *s, int n);
void func_02039b7c(void *a, UnkMdl_0201723c *m, int n);
void func_020174a8(UnkObj_0201723c *o);
}

#pragma thumb on

static inline UnkHash_0201723c MkHash_0201723c(const char *str)
{
    UnkHash_0201723c t;
    t.v = func_0203b000(&t, str);
    return t;
}

static inline void Set_0201723c(s32 *o, fx32 x, fx32 y, fx32 z)
{
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

static inline UnkHash_0201723c NoneH_0201723c(void)
{
    UnkHash_0201723c t;
    t.v = -1;
    return t;
}

static inline UnkHash_0201723c NoneH2_0201723c(void)
{
    return NoneH_0201723c();
}

extern "C" BOOL func_0201723c(UnkObj_0201723c *o)
{
    void *arr[3];
    switch (o->f64) {
    case 0:
    default:
        switch (o->f60) {
        case 0:
            if (data_027e006c->f778 == 9) {
                const char *name;

                /* name is set inside the call: the -1 hash (last argument) is evaluated before it */
                arr[0] = func_020383d0(MkHash_0201723c(name = data_02104264), data_0210426c, 0, NoneH_0201723c(), 0, 0);
                if (name) {
                    arr[1] = func_020383d0(MkHash_0201723c(name), data_02104278, 0, NoneH2_0201723c(), 0, 0);
                    arr[2] = func_020383d0(MkHash_0201723c(name), data_02104284, 0, NoneH2_0201723c(), 0, 0);
                    o->f40 = func_02039498(arr, 3);
                    o->f40->f18 = 0;
                    o->f40->f44 = 0x266;
                    o->f40->f2e = 0;
                    if (arr[0] != 0) {
                        func_020051b0(data_021145c4, arr[0]);
                    }
                    if (arr[1] != 0) {
                        func_020051b0(data_021145c4, arr[1]);
                    }
                    if (arr[2] != 0) {
                        func_020051b0(data_021145c4, arr[2]);
                    }
                    func_0200ef58(o);
                }
            } else {
                func_0200efb4(o, MkHash_0201723c(data_02104264), data_0210426c, 1);
            }
            break;
        case 2:
            func_0200efb4(o, MkHash_0201723c(data_02104264), data_02104284, 1);
            break;
        case 1:
            func_0200efb4(o, MkHash_0201723c(data_02104264), data_02104278, 1);
            break;
        }
        break;
    case -10:
        func_0200efb4(o, MkHash_0201723c(data_02104264), data_0210428c, 1);
        break;
    case -5:
        func_0200efb4(o, MkHash_0201723c(data_02104264), data_0210429c, 1);
        break;
    case 2:
        func_0200efb4(o, MkHash_0201723c(data_02104264), data_021042ac, 1);
        break;
    case 5:
        func_0200efb4(o, MkHash_0201723c(data_02104264), data_021042b4, 1);
        break;
    case 10:
        func_0200efb4(o, MkHash_0201723c(data_02104264), data_021042bc, 1);
        break;
    case 15:
        func_0200efb4(o, MkHash_0201723c(data_02104264), data_021042c4, 1);
        break;
    }
    o->f40->fe = 0;
    func_02039b7c(data_027e0188, o->f40, 1);
    func_020174a8(o);
    if (o->f5c == 1) {
        UnkVec_0201723c v;
        Set_0201723c((s32 *)&v, 0x800, 0x800, 0x800);
        o->f34 = v;
    } else if (o->f5c == 2) {
        UnkMdl_0201723c *m = o->f40;
        UnkVec_0201723c v;
        Set_0201723c((s32 *)&v, 0x2000, 0x2000, 0x2000);
        o->f34 = v;
        m->f40 = 1;
        m->f41 = 1;
    }
    data_027e006c->f60->v5c(o);
    return TRUE;
}

#pragma thumb reset
