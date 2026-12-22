// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkFx_0205ae00 {
    s32 v;
    UnkFx_0205ae00() {}
    UnkFx_0205ae00(s32 x) : v(x) {}
    UnkFx_0205ae00(const UnkFx_0205ae00 &o) : v(o.v) {}
};

struct UnkVec_0205ae00 {
    UnkFx_0205ae00 x;
    UnkFx_0205ae00 y;
    UnkFx_0205ae00 z;
    UnkVec_0205ae00() {}
    UnkVec_0205ae00(s32 a, s32 b, s32 c) : x(a), y(b), z(c) {}
    UnkVec_0205ae00(const UnkVec_0205ae00 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct UnkNode_0205ae00 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const char *s);
    virtual void v05();
    virtual void v06(u16 volume);
    virtual void v07(const UnkFx_0205ae00 &freq);
    virtual void v08(const UnkVec_0205ae00 &pos, const UnkVec_0205ae00 &vel);
    virtual void v09(const UnkFx_0205ae00 &pan);
    virtual void v0a();
    virtual void v0b(const UnkFx_0205ae00 &min, const UnkFx_0205ae00 &max);
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(s32 loop);
    virtual void v19(s32 index, const UnkFx_0205ae00 &value);
};

typedef struct {
    u8 pad0[0x73c];
    void *f73c;
    u8 pad740[0xd0];
    UnkNode_0205ae00 *f810;
    UnkNode_0205ae00 *f814;
    UnkFx_0205ae00 f818[4];
    UnkFx_0205ae00 f828[4];
    u8 f838[4];
    u8 pad83c[0x90];
    s32 f8cc;
    void *f8d0;
    s32 f8d4;
    u8 f8d8;
    u8 f8d9;
    u8 f8da;
    u8 pad8db;
    UnkFx_0205ae00 f8dc;
    UnkFx_0205ae00 f8e0;
    s32 f8e4;
    u8 f8e8;
    u8 pad8e9[3];
    UnkFx_0205ae00 f8ec;
    s32 f8f0[4];
    UnkFx_0205ae00 f900[4];
    s32 f910;
    s32 f914;
    s32 f918;
} UnkStruct_0205ae00;

extern "C" {
extern char data_02109e4c[];
extern char data_02109e70[];
extern char data_02109e80[];
extern char data_02109e8c[];
extern char data_02109e98[];
extern char data_02109ea4[];
extern char data_02109eac[];
extern char data_02109eb0[];
extern char data_02109eb8[];
extern char data_02109ec0[];
extern char data_02109ec8[];
extern char data_02109ed0[];
extern char data_02109edc[];
extern char data_02109ee4[];
extern char data_02109eec[];
extern char data_02109ef8[];
extern char data_02109efc[];
extern char data_02109f08[];
extern char data_02109f0c[];
extern char data_02109f10[];
extern char data_02109f14[];
extern char data_02109f1c[];
extern char data_02109f20[];
extern char data_02109f24[];
extern char data_02109f2c[];
extern char data_02109f30[];
extern char data_02109f34[];
extern char data_02109f40[];
extern char data_02109f48[];
extern char data_02109f54[];
extern char data_02109f64[];
extern char data_02109f6c[];
extern char data_02109f74[];
extern char data_02109f7c[];
extern char data_02109f84[];
extern char data_02109f8c[];
extern char data_02109f94[];
extern char data_02109f9c[];
extern char data_02109fa4[];
extern char data_02109fb0[];
extern char data_02109fb8[];
extern char data_02109fc0[];
extern char data_02109fc8[];
extern char data_02109fd0[];
extern char data_02109fd8[];
extern char data_02109fe4[];
extern char data_02109ff0[];
extern char data_02109ffc[];
extern char data_0210a008[];
extern char data_0210a014[];
extern char data_0210a01c[];
extern char data_0210a02c[];
extern char data_0210a038[];
extern char data_0210a044[];
extern char data_0210a050[];
extern char data_0210a05c[];
extern char data_0210a064[];
extern char data_0210a070[];
extern char data_0210a07c[];
extern char data_0210a08c[];
extern char data_0210a09c[];
extern s32 data_02109624;

extern s32 data_02118b48;             /* randomisation type being parsed */
extern s32 data_02118b4c;             /* parameter index being parsed */
extern s32 data_02118b50;             /* construction guards */
extern UnkFx_0205ae00 data_02118b54;             /* minmax: minimum */
extern s32 data_02118b58;
extern s32 data_02118b5c;
extern s32 data_02118b60;
extern s32 data_02118b64;
extern UnkVec_0205ae00 data_02118b68; /* position being parsed */

s32 func_020591e8(UnkStruct_0205ae00 *o, const char *s);
s32 func_02056dd4(UnkStruct_0205ae00 *o, const char *a, const char *b);
s32 func_02056e10(UnkStruct_0205ae00 *o, const char *a);
s32 func_02056e34(UnkStruct_0205ae00 *o, const char *a);
const char *func_02056d8c(UnkStruct_0205ae00 *o, s32 depth);
s32 func_0205603c(const char *s);
void *func_02058150(void *m, s32 id);
void *func_020582bc(void *m, const char *name);
void *func_02058348(void *m, s32 id);
s32 func_02058f98(void *e);
s32 func_020595ac(void *n, void *group);
s32 func_0205965c(void *n, void *data);
s32 func_0205966c(void *n, s32 type);
s32 func_0205b950(void *n, s32 interval);
s32 func_0205b958(void *n, s32 enable);
s32 func_02056fd0(const char *s);
void func_02056f80(UnkFx_0205ae00 *out, const char *s);
s32 func_02057010(const char *a, const char *b);
s32 func_02057018(const char *a, const char *b);
s32 func_0205c674(void *n, void *data, u32 pos);
s32 *func_0205d2ec(void *n, void *key);

static inline UnkFx_0205ae00 UnkParse_0205ae00(const char *s) {
    UnkFx_0205ae00 f;
    func_02056f80(&f, s);
    return f;
}

s32 func_0205ae00(UnkStruct_0205ae00 *o, const char *s) {
    s32 b;
    UnkNode_0205ae00 *n;
    s32 r = func_020591e8(o, s);

    if (r != 0) {
        return r;
    }
    n = 0;
    if (o->f810 != 0) {
        n = o->f810;
    } else if (o->f814 != 0) {
        n = o->f814;
    }
    if (n != 0) {
        if (func_02056dd4(o, data_02109eac, data_02109eb0) == 1) {
            n->v04(s);
        } else if (func_02056dd4(o, data_02109eb8, data_02109eb0) == 1) {
            void *g = func_02058150(o->f73c, func_0205603c(s));
            if (g != 0) {
                func_020595ac(n, g);
            }
        } else if (func_02056e10(o, data_02109ec0) == 1) {
            if (func_02056e34(o, data_02109ec8) == 1) {
                b = 1;
                if (s[0] == '0') {
                    b = 0;
                }
                func_0205b958(n, b);
            } else if (func_02056e34(o, data_02109ed0) == 1) {
                func_0205b950(n, func_02056fd0(s));
            }
        } else if (func_02056dd4(o, data_02109edc, data_02109ee4)) {
            n->v06(func_02056fd0(s));
        } else if (func_02056dd4(o, data_02109eec, data_02109ee4)) {
            n->v07(UnkParse_0205ae00(s));
        } else if (func_02056dd4(o, data_02109ef8, data_02109ee4)) {
            n->v09(UnkParse_0205ae00(s));
        } else if (func_02056e10(o, data_02109efc)) {
            if (!(data_02118b60 & 1)) {
                data_02118b68.x = 0;
                data_02118b68.y = 0;
                data_02118b68.z = 0;
                data_02118b60 |= 1;
            }
            if (func_02056e34(o, data_02109f08)) {
                data_02118b68.x = UnkParse_0205ae00(s);
            } else if (func_02056e34(o, data_02109f0c)) {
                data_02118b68.y = UnkParse_0205ae00(s);
            } else if (func_02056e34(o, data_02109f10)) {
                data_02118b68.z = UnkParse_0205ae00(s);
                n->v08(UnkVec_0205ae00(data_02118b68), UnkVec_0205ae00(0, 0, 0));
            }
        } else if (func_02056e10(o, data_02109f14)) {
            /* Must stay a function-local static: it is always written before it is
             * read, so the compiler promotes it to a register. That promotion
             * changes how constants are reused in the whole function. The object
             * still carries an unreferenced 4-byte .bss for it, which the
             * linker script does not place. */
            static s32 max;
            if (!(data_02118b58 & 1)) {
                data_02118b58 |= 1;
            }
            if (!(data_02118b50 & 1)) {
                data_02118b50 |= 1;
            }
            if (func_02056e34(o, data_02109f1c)) {
                data_02118b54 = UnkParse_0205ae00(s);
            }
            if (func_02056e34(o, data_02109f20)) {
                max = UnkParse_0205ae00(s).v;
                n->v0b(UnkFx_0205ae00(data_02118b54), UnkFx_0205ae00(max));
            }
        } else if (func_02056dd4(o, data_02109f24, data_02109ee4)) {
            if (func_02057018(s, data_02109f2c) == 0) {
                func_0205966c(n, 0);
            } else if (func_02057018(s, data_02109f30) == 0) {
                func_0205966c(n, 1);
            } else if (func_02057018(s, data_02109f34) == 0) {
                func_0205966c(n, 2);
            }
        } else if (func_02056dd4(o, data_02109f40, data_02109ee4)) {
            b = 1;
            if (s[0] == '0') {
                b = 0;
            }
            n->v18(b);
        } else if (func_02056e10(o, data_02109f48)) {
            if (func_02057010(data_02109f54, func_02056d8c(o, -1)) != 0) {
                if (func_02056e34(o, data_02109f64)) {
                    data_02118b4c = func_02056fd0(s);
                } else if (func_02056e34(o, data_02109ee4)) {
                    UnkFx_0205ae00 value;
                    func_02056f80(&value, s);
                    n->v19(data_02118b4c - 1, UnkFx_0205ae00(value));
                }
            }
        } else if (func_02056e10(o, data_02109f6c)) {
            if (o->f810 != 0 && func_02057010(data_02109e70, func_02056d8c(o, -1)) == 0) {
                if (!(data_02118b5c & 1)) {
                    data_02118b5c |= 1;
                }
                if (!(data_02118b64 & 1)) {
                    data_02118b64 |= 1;
                }
                if (func_02056e34(o, data_02109f24)) {
                    if (func_02057018(s, data_02109f74) == 0) {
                        data_02118b48 = 0;
                    } else if (func_02057018(s, data_02109f7c) == 0) {
                        data_02118b48 = 1;
                    } else if (func_02057018(s, data_02109ef8) == 0) {
                        data_02118b48 = 2;
                    } else if (func_02057018(s, data_02109f84) == 0) {
                        data_02118b48 = 3;
                    }
                } else if (func_02056e34(o, data_02109f8c)) {
                    o->f838[data_02118b48] = s[0] != '0' ? 1 : 0;
                } else if (func_02056e34(o, data_02109f1c)) {
                    o->f818[data_02118b48] = UnkParse_0205ae00(s);
                } else if (func_02056e34(o, data_02109f20)) {
                    o->f828[data_02118b48] = UnkParse_0205ae00(s);
                }
            }
        } else if (func_02056e10(o, data_02109e80)) {
            if (o->f810 != 0 && func_02056e34(o, data_02109eb0)) {
                void *d = func_020582bc(o->f73c, s);
                if (d != 0 && func_02058f98(d) == data_02109624) {
                    func_0205965c(o->f810, d);
                }
            }
        } else if (func_02056e10(o, data_02109e8c)) {
            if (o->f814 != 0) {
                if (func_02056e34(o, data_02109ee4)) {
                    if (func_02057010(data_02109f94, s) == 0) {
                        o->f8cc = 0;
                    } else if (func_02057010(data_02109f9c, s) == 0) {
                        o->f8cc = 1;
                    } else if (func_02057010(data_02109fa4, s) == 0) {
                        o->f8cc = 2;
                    } else if (func_02057010(data_02109fb0, s) == 0) {
                        o->f8cc = 5;
                    } else if (func_02057010(data_02109fb8, s) == 0) {
                        o->f8cc = 3;
                    } else if (func_02057010(data_02109fc0, s) == 0) {
                        o->f8cc = 4;
                    }
                }
                if (o->f8cc == 1) {
                    if (func_02056e34(o, data_02109f24)) {
                        if (func_02057010(data_02109fc8, s) == 0) {
                            o->f8d4 = 1;
                        } else if (func_02057010(data_02109fd0, s) == 0) {
                            o->f8d4 = 0;
                        }
                    } else if (func_02056e34(o, data_02109fd8)) {
                        o->f8d8 = s[0] != '0' ? 1 : 0;
                    } else if (func_02056e34(o, data_02109fe4)) {
                        o->f8d9 = func_02056fd0(s);
                    }
                } else if (o->f8cc == 2) {
                    if (func_02056e34(o, data_02109ff0)) {
                        o->f8da = s[0] != '0' ? 1 : 0;
                    }
                } else if (o->f8cc == 0) {
                    if (func_02056e34(o, data_02109f1c)) {
                        o->f8dc = UnkParse_0205ae00(s);
                    } else if (func_02056e34(o, data_02109f20)) {
                        o->f8e0 = UnkParse_0205ae00(s);
                    } else if (func_02056e34(o, data_02109ffc)) {
                        o->f8e4 = func_02056fd0(s);
                    }
                } else if (o->f8cc == 5) {
                    if (func_02056e34(o, data_0210a008)) {
                        if (func_02057010(data_0210a014, s) == 0) {
                            o->f914 = 1;
                        } else if (func_02057010(data_02109f64, s) == 0) {
                            o->f914 = 0;
                        }
                    } else if (func_02056e34(o, data_02109ffc)) {
                        o->f918 = func_02056fd0(s);
                    }
                } else if (o->f8cc == 3) {
                    /* no parameters */
                } else if (o->f8cc == 4) {
                    /* no parameters */
                }
            }
        } else if (func_02056dd4(o, data_02109e4c, data_02109eb0)) {
            if (o->f814 != 0 && func_02057010(data_0210a01c, func_02056d8c(o, -1)) == 0) {
                o->f8d0 = func_02058348(o->f73c, func_0205603c(s));
                if (o->f8d0 != 0) {
                    func_0205c674(o->f814, o->f8d0, 0x7fffffff);
                }
            }
        } else if (func_02056dd4(o, data_02109f84, data_0210a02c)) {
            if (o->f814 != 0 && func_02057010(data_02109e4c, func_02056d8c(o, -1)) == 0 && o->f8d0 != 0) {
                s32 *e = func_0205d2ec(o->f814, o->f8d0);
                if (e != 0) {
                    *e = func_02056fd0(s);
                }
            }
        } else if (func_02056e10(o, data_02109ea4)) {
            if (func_02056e34(o, data_0210a038)) {
                o->f8e8 = s[0] != '0' ? 1 : 0;
            } else if (func_02056e34(o, data_0210a044)) {
                o->f8ec = UnkParse_0205ae00(s);
            }
            o->f910 = 0;
        } else if (func_02056e10(o, data_02109e98)) {
            if (func_02056e34(o, data_02109efc)) {
                o->f8f0[o->f910] = func_02056fd0(s) << 12;
            } else if (func_02056e34(o, data_0210a050)) {
                o->f900[o->f910] = UnkParse_0205ae00(s);
            }
        } else if (func_02056e10(o, data_0210a05c)) {
        } else if (func_02056e10(o, data_0210a064)) {
        } else if (func_02056e10(o, data_0210a070)) {
        } else if (func_02056e10(o, data_0210a07c)) {
        } else if (func_02056e10(o, data_02109f6c)) {
        } else if (func_02056e10(o, data_0210a08c)) {
        } else if (func_02056e10(o, data_02109f64)) {
        } else if (func_02056e10(o, data_0210a09c)) {
        }
    }
    return 0;
}
}

#pragma thumb reset
