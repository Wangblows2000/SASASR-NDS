// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkNode_020591e8 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const char *s);
};

struct UnkItem_020591e8 : UnkNode_020591e8 {
    u8 pad4[0x38];
    s32 f3c;
    u8 pad40[0x10];
    s32 f50;
    u8 pad54[3];
    u8 f57;
    u8 pad58;
    u8 f59;
    u8 pad5a[2];
    u8 f5c;
};

typedef struct {
    u8 pad0[0x73c];
    void *f73c;
    char f740[0x40];
    char f780[0x80];
    UnkNode_020591e8 *f800;
    UnkNode_020591e8 *f804;
    UnkNode_020591e8 *f808;
    UnkItem_020591e8 *f80c;
} UnkStruct_020591e8;

extern "C" {
extern char data_021097ac[];
extern char data_02109770[];
extern char data_02109780[];
extern char data_021097b4[];
extern char data_021097c0[];
extern char data_02109790[];
extern char data_021097cc[];
extern char data_0210979c[];
extern char data_021097d8[];
extern char data_021097e0[];
extern char data_021097e8[];
extern char data_021097f4[];
extern char data_021097f8[];
extern char data_02109804[];
extern char data_02109810[];
extern char data_02109818[];
extern char data_02109820[];

s32 func_02056dd0(UnkStruct_020591e8 *o);
s32 func_02056dd4(UnkStruct_020591e8 *o, const char *a, const char *b);
void func_02057e00(void *m, void *p);
void func_02057e64(void *m, void *p);
void func_02057fe8(void *m, s32 id, u32 h);
void func_02057ec8(void *m, s32 id, u32 h);
void func_0205809c(void *m, s32 id, u32 h);
u32 func_0205603c(const char *s);
s32 func_02058f90(void *e);
s32 func_02057018(const char *a, const char *b);
void func_0205708c(char *dst, const char *src, s32 n);
void func_0205706c(char *s);
void func_02056ff4(char *buf, s32 n, const char *fmt, ...);
void func_02058870(void *m, void *p, char *buf);
s32 func_02056fd0(const char *s);

s32 func_020591e8(UnkStruct_020591e8 *o, const char *s) {
    char buf[0x80];
    s32 r;
    u32 h;

    r = func_02056dd0(o);
    if (r != 0) {
        return r;
    }
    if (func_02056dd4(o, data_02109770, data_021097ac) == 1) {
        if (o->f800 != 0) {
            o->f800->v04(s);
            func_02057e00(o->f73c, o->f800);
        }
    } else if (func_02056dd4(o, data_02109780, data_021097ac) == 1) {
        if (o->f804 != 0) {
            o->f804->v04(s);
            func_02057e00(o->f73c, o->f804);
        }
    } else if (func_02056dd4(o, data_02109780, data_021097b4) == 1) {
        if (o->f804 != 0) {
            h = func_0205603c(s);
            func_02057fe8(o->f73c, func_02058f90(o->f804), h);
        }
    } else if (func_02056dd4(o, data_02109780, data_021097c0) == 1) {
        if (o->f804 != 0) {
            h = func_0205603c(s);
            func_02057fe8(o->f73c, func_02058f90(o->f804), h);
        }
    } else if (func_02056dd4(o, data_02109790, data_021097ac) == 1) {
        if (o->f808 != 0) {
            o->f808->v04(s);
            func_02057e64(o->f73c, o->f808);
        }
    } else if (func_02056dd4(o, data_02109790, data_021097c0) == 1) {
        if (o->f808 != 0) {
            h = func_0205603c(s);
            func_02057ec8(o->f73c, func_02058f90(o->f808), h);
        }
    } else if (func_02056dd4(o, data_02109790, data_021097cc) == 1) {
        if (o->f808 != 0) {
            h = func_0205603c(s);
            func_0205809c(o->f73c, func_02058f90(o->f808), h);
        }
    } else if (func_02056dd4(o, data_0210979c, data_021097ac) == 1) {
        o->f80c->v04(s);
    } else if (func_02056dd4(o, data_0210979c, data_021097d8) == 1) {
        if (func_02057018(data_021097e0, s) == 0) {
            o->f80c->f5c = 3;
        } else {
            o->f80c->f5c = 0;
        }
    } else if (func_02056dd4(o, data_0210979c, data_021097e8) == 1) {
        if (func_02057018(data_021097f4, s) == 0) {
            o->f80c->f59 = 1;
        } else {
            o->f80c->f59 = 0;
        }
    } else if (func_02056dd4(o, data_0210979c, data_021097f8) == 1) {
    } else if (func_02056dd4(o, data_0210979c, data_02109804) == 1) {
        func_0205708c(o->f780, s, 0x80);
        func_0205706c(o->f780);
        func_0205706c(o->f740);
        func_02056ff4(buf, 0x80, data_02109810, o->f740, o->f780);
        o->f80c->f50 = 0;
        func_02058870(o->f73c, o->f80c, buf);
    } else if (func_02056dd4(o, data_0210979c, data_02109818) == 1) {
        o->f80c->f3c = func_02056fd0(s);
    } else if (func_02056dd4(o, data_0210979c, data_02109820) == 1) {
        o->f80c->f57 = s[0] != '0' ? 1 : 0;
    }
    return 0;
}
}

#pragma thumb reset
