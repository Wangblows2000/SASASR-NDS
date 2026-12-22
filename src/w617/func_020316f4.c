// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Snd_020316f4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void SetBgm(u16);
    virtual void v25();
    virtual void Fade(s32);
    virtual void v27();
    virtual void Stop(s32);
};

struct Obj60_020316f4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void Run();
    virtual void v06();
    virtual void Finish();
};

struct Anim_020316f4 {
    u8 pad0[8];
    u8 b8;
    u8 b9;
    u8 pada[0x10 - 0xa];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1c;
};

struct Model_020316f4 {
    u8 pad0[4];
    Anim_020316f4 *f4;
    u8 pad8[0x18 - 8];
    Anim_020316f4 *f18;
    u8 pad1c[4];
    s32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2c;
    s32 f30;
};

struct F50_020316f4 {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
};

struct Racer_020316f4 {
    u8 pad0[0x834];
    s32 f834;
};

struct Timer_020316f4 {
    u32 dur;
    u8 flag;
    u8 pad[3];
    u32 end;
};

struct Obj_020316f4 {
    u8 pad0[0x48];
    Model_020316f4 *f48;
    void *f4c;
    F50_020316f4 *f50;
    u8 pad54[0x60 - 0x54];
    Obj60_020316f4 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x77c - 0x778];
    s32 f77c;
    s32 f780;
    u8 b784;
    u8 pad785[0x788 - 0x785];
    s32 f788;
    u8 b78c;
    u8 pad78d;
    u8 b78e;
    u8 pad78f[0x794 - 0x78f];
    u8 b794;
    u8 pad795[0x798 - 0x795];
    u32 f798;
    u32 f79c;
    u32 f7a0;
    u8 b7a4;
    u8 pad7a5[0x7a8 - 0x7a5];
    s32 f7a8;
    u8 pad7ac[0x7b0 - 0x7ac];
    s32 f7b0;
    u8 pad7b4[0x7c4 - 0x7b4];
    Timer_020316f4 timer;
};

struct Ent94_020316f4 {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[0x28 - 0x1c];
};

struct G94_020316f4 {
    s32 cur;
    u8 pad4[8];
    Ent94_020316f4 *tab;
};

struct G1c4_020316f4 {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u8 pad12[0x1c - 0x12];
    s32 f1c;
};

struct G64_020316f4 {
    u8 pad0[0x174];
    u8 a174[0x5c];
    u8 a1d0[0xbce - 0x1d0];
    u8 bbce;
};

struct G18_020316f4 {
    s32 f0;
};

struct Rand_020316f4 {
    u64 x;
    u64 mul;
    u64 add;
};

struct Vec_020316f4 {
    s32 x, y, z;
};

extern "C" {

extern void *data_027e018c;
extern G94_020316f4 *data_027e0094;
extern Rand_020316f4 data_02115134;
extern G1c4_020316f4 *data_021151c4;
extern Obj_020316f4 *data_027e006c;
extern void *data_027e0070;
extern void *data_02118ba8;
extern Racer_020316f4 *data_027e0074[];
extern G18_020316f4 *data_02114f18;
extern void *data_021151ec;
extern G64_020316f4 *data_027e0064;

void func_0200733c(void *, s32);
void func_0203c2bc(void *, u32, s32);
void func_0203c2a8(void *, u32, s32, s32);
void func_0205e118(u32, s32, s32);
void func_0200ffa4(Model_020316f4 *);
void *func_02043154(void *);
s32 func_02042944(void *);
BOOL func_02041f6c(void *, s32);
s32 func_0204294c(void *, s32);
BOOL func_020072f8(void *);
BOOL func_02042f34(void *);
void *func_02042ecc(void *);
void func_02047224(void *, s32);
s32 func_02042778(void *);
void func_020428d0(void *, s32);
void func_02018090(void);
Snd_020316f4 *func_0205e478(void);
s32 func_020d016c(void);
s32 func_020d017c(void);
void func_0203d9dc(s32, s32);
void func_0203f4f4(s32, s32);
void func_020071c4(void *);
void func_0200780c(void *);
void func_0205f040(void *, void *);
BOOL func_02007294(void *, u32, u32);
BOOL func_02042958(void *, s32);
u32 func_020427c0(void *);
u32 func_02042800(void *);
void func_02031e94(Obj_020316f4 *, s32);
void func_02007214(void *);
void func_020103c4(Model_020316f4 *, s32, s32);
void func_02027278(Racer_020316f4 *, s32);
s32 func_020104bc(Model_020316f4 *);
void func_02033168(void *, s32);
s32 func_020339e8(void *, Vec_020316f4 *);
void func_02033de0(void *, s32);
BOOL func_0203c8f8(void *);
void func_0203c8fc(void *, s32);
void func_02012364(Anim_020316f4 *);
void func_02029038(Racer_020316f4 *);
void func_020075e0(void *);
void func_020078fc(void *, s32);
void func_020297c0(Racer_020316f4 *);
void func_020312bc(Obj_020316f4 *);
void func_02030ee4(Obj_020316f4 *);
void func_020314a8(Obj_020316f4 *);
void func_02015100(void *, void *);
void func_020316f4(Obj_020316f4 *o);

}

#pragma thumb on
#pragma opt_propagation off

static inline BOOL IsMode2_020316f4(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline u32 Rand_020316f4_(Rand_020316f4 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline BOOL Check_020316f4(void) {
    G18_020316f4 *g = data_02114f18;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (g->f0 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline Racer_020316f4 *Find_020316f4(void) {
    s32 n;
    s32 i;
    i = 0;
    n = data_027e006c->f774;
    if (n > 0) {
        do {
            if (data_027e0074[i]->f834 == 0) {
                return data_027e0074[i];
            }
            i++;
        } while (i < n);
    }
    return data_027e0074[0];
}

static inline void TimerStart_020316f4(Timer_020316f4 *t, u32 dur, u8 flag) {
    t->dur = dur;
    t->flag = flag;
    t->end = dur + *(vu32 *)0x02fffc3c;
}

/* Mode is fixed to 1 here; the test for 3 survives because opt_propagation is off. */
static inline void SetAnim_020316f4(Obj_020316f4 *o) {
    s32 a = 1;
    Anim_020316f4 *p = o->f48->f4;
    p->b9 = 0;
    p->f10 = 0;
    p->f18 = 0;
    p->f1c = -1;
    if (a == 3) {
        o->f788 /= 2;
    }
    func_020103c4(o->f48, 1, 0);
}

void func_020316f4(Obj_020316f4 *o)
{
    s32 i;
    u32 u;
    s32 ok;
    s32 a;

    if (o->b78c == 0 && o->b78e == 0) {
        if (o->b7a4 != 0 && o->f50->b10 == 0 && o->f50->b11 == 0) {
            o->b7a4 = 0;
            func_0200733c(o->f4c, 1);
        }
        if (data_027e0094->tab[data_027e0094->cur].f18 == 5) {
            if (Rand_020316f4_(&data_02115134, 500) == 0 && data_021151c4->f1c == 0 && data_021151c4->b11 == 0) {
                func_0203c2bc(data_021151c4, 0x7fff, 0xf);
                func_0203c2a8(data_021151c4, 0x7fff, 0, 0x1000);
                func_0205e118(0x3977522e, 0, 0);
            }
        }
        func_0200ffa4(o->f48);
        switch (o->f77c) {
        case 0:
            if (func_02042944(func_02043154(data_027e018c)) == 0xc9) {
                ok = 1;
                u = 0;
                do {
                    if (func_02041f6c(func_02043154(data_027e018c), u)) {
                        s32 s = func_0204294c(func_02043154(data_027e018c), u);
                        if (s != 0xc9 && s != 0xca) {
                            ok = 0;
                            break;
                        }
                    }
                } while (++u < 4);
                if (ok) {
                    if (o->f7b0 == 1 && func_020072f8(o->f4c)) {
                        o->f7b0 = 0;
                    }
                    if (o->f7a0 == 0) {
                        if (!IsMode2_020316f4() && data_027e018c != 0 && func_02042f34(data_027e018c)) {
                            func_02047224(func_02042ecc(data_027e018c), 1);
                        }
                        o->f7a0 = *(vu32 *)0x02fffc3c;
                    }
                    if (func_02042778(func_02043154(data_027e018c)) < 0x10 || *(vu32 *)0x02fffc3c > o->f7a0 + 0xb4) {
                        func_020428d0(func_02043154(data_027e018c), 0xca);
                        if (IsMode2_020316f4() || func_02042f34(data_027e018c)) {
                            func_02018090();
                            func_0205e478()->Stop(0);
                            func_0205e478()->Fade(0x46);
                            func_0203d9dc(2, func_020d016c());
                            func_0203f4f4(2, func_020d017c());
                            func_020071c4(data_027e006c->f4c);
                            func_0200780c(data_027e006c->f4c);
                        } else {
                            func_0205f040(data_02118ba8, ((Obj_020316f4 *)data_027e0070)->f50);
                            func_0205e478()->Fade(0x46);
                        }
                    }
                } else if (!IsMode2_020316f4() && !func_02042f34(data_027e018c) && *(vu32 *)0x02fffc3c > o->f79c + 0x168 && o->f7b0 < 1 && func_02007294(o->f4c, 0x1959c577, 0x61fc249e)) {
                    o->f7b0 = 1;
                }
            } else if (func_02042944(func_02043154(data_027e018c)) == 0xca) {
                if (func_02042958(func_02043154(data_027e018c), 0xca)) {
                    u32 n = func_020427c0(func_02043154(data_027e018c));
                    n += func_02042800(func_02043154(data_027e018c));
                    if (n < 10) {
                        n = 10;
                    }
                    if (n > 240) {
                        n = 240;
                    }
                    func_02031e94(o, n + 0xb4);
                }
            } else if (func_02042944(func_02043154(data_027e018c)) == 0xcb) {
                u32 now = *(vu32 *)0x02fffc3c;
                if (o->f798 <= now + 0xb4) {
                    u32 t = *(vu32 *)0x02fffc3c;
                    o->f780 = 0xb4;
                    o->f798 = 0;
                    o->b784 = 0;
                    func_02007214(o->f4c);
                    o->f77c = 1;
                    func_020103c4(o->f48, 0, 0);
                    i = 0;
                    if (data_027e006c->f774 > 0) {
                        do {
                        func_02027278(data_027e0074[i], 1);
                            i++;
                        } while (i < data_027e006c->f774);
                    }
                }
            } else {
                func_020428d0(func_02043154(data_027e018c), 0xca);
            }
            break;
        case 1:
            if (o->b794 != 0 && o->b78c != 0) {
                break;
            }
            if (o->b784 != 0) {
                Vec_020316f4 v;
                void *p = data_027e0070;
                func_02033168(p, func_020104bc(o->f48));
                p = data_027e0070;
                v.x = o->f48->f28;
                v.y = o->f48->f2c;
                v.z = o->f48->f30;
                func_02033de0(p, func_020339e8(p, &v));
                if (Check_020316f4()) {
                    Racer_020316f4 *r;
                    if (data_027e0064->bbce == 0) {
                        func_020103c4(o->f48, 6, 0);
                        func_02012364(o->f48->f18);
                    } else if (o->f780 != 0) {
                        func_02007214(o->f4c);
                    }
                    o->f77c = 1;
                    r = Find_020316f4();
                    if (r != 0) {
                        func_02029038(r);
                    }
                    o->b784 = 0;
                    func_020075e0(data_027e006c->f4c);
                    func_020078fc(data_027e006c->f4c, 0);
                    i = 0;
                    if (data_027e006c->f774 > 0) {
                        do {
                        func_02027278(data_027e0074[i], 1);
                            i++;
                        } while (i < data_027e006c->f774);
                    }
                    func_0205e478()->SetBgm((u16)((Obj_020316f4 *)data_027e0070)->f50);
                    func_0205e478()->Fade(0x46);
                }
            } else {
                Model_020316f4 *m = o->f48;
                if (m->f20 == 6) {
                    if (m->f18->b8 == 0) {
                        func_020103c4(m, 0, 0x3c);
                        if (o->f780 != 0) {
                            func_02007214(o->f4c);
                        }
                    }
                } else if (--o->f780 <= 0) {
                    o->f77c = 2;
                    if (data_027e0064->bbce == 0) {
                        func_020103c4(m, 0, 0);
                    }
                    if (o->timer.dur != 0) {
                        TimerStart_020316f4(&o->timer, o->timer.dur, o->timer.flag);
                    }
                }
            }
            i = 0;
            if (data_027e006c->f774 > 0) {
                do {
                func_020297c0(data_027e0074[i]);
                    i++;
                } while (i < data_027e006c->f774);
            }
            break;
        case 2:
            if (data_027e0064->bbce != 0) {
                if (--o->f788 == 0) {
                    o->f788 = 0x1e;
                    do {
                        switch (Rand_020316f4_(&data_02115134, 4)) {
                        case 0:
                            a = 1;
                            break;
                        case 1:
                            a = 0;
                            break;
                        case 2:
                            a = 2;
                            break;
                        case 3:
                            a = 3;
                            break;
                        }
                    } while (a == o->f48->f20);
                    SetAnim_020316f4(o);
                }
            }
            func_020312bc(o);
            o->f60->Run();
            break;
        case 3:
            if (o->timer.flag == 0) {
                func_020312bc(o);
            }
            o->f60->Finish();
            break;
        }
    }
    func_02030ee4(o);
    func_020314a8(o);
    if (++o->f7a8 % 60 == 0) {
        u8 *p = data_027e0064->a174;
        func_02015100(p, p + 0x5c);
    }
}

#pragma opt_propagation reset
#pragma thumb reset
