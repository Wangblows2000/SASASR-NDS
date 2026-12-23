// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x60 - 0x54];
    s32 f60;
} Player_02021eec;

typedef struct {
    s32 n;
    u8 pad4[4];
    Player_02021eec *tab[1];
} List_02021eec;

static inline s32 Count_02021eec(const List_02021eec *l)
{
    return l->n;
}

struct Game_02021eec {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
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
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void Draw();
    virtual void v1c();
    virtual void v1d();
    virtual void Update();
    virtual void Finish();
    u32 f4;
    u8 *f8;
    List_02021eec fc;
    u8 pad18[0x1a4 - 0x18];
    u8 f1a4[0x214 - 0x1a4];
    s32 f214;
    u8 pad218[0x21c - 0x218];
    s32 f21c;
    u8 pad220[0x22c - 0x220];
    s32 f22c;
};

extern "C" {
extern u8 *data_027e006c;
extern void *data_021145fc;
void func_02022144(Game_02021eec *o, s32 v);
s32 func_02020f90(List_02021eec *l, u8 *racer);
void func_0205e118(u32 id, s32 a, s32 b);
void func_0202112c(List_02021eec *l, s32 idx);
s32 func_02022270(Game_02021eec *o, s32 v);
void func_02020900(void *p, s32 a, s32 b);
void func_02007690(void *p);
void func_0200c45c(void *p, s32 a, s32 b);
void func_02021420(Game_02021eec *o);
void func_020215d0(Game_02021eec *o, s32 a);
void func_0202156c(Game_02021eec *o);
void func_02030c44(void *p, s32 a);
void func_02007898(void *p);
void func_020077bc(void *p);
BOOL func_02031f90(void *p);
void func_0200c688(void *p, u8 *q, s32 a);
void func_0200c778(void *p);
void func_02021550(Game_02021eec *o);
void func_020214b0(Game_02021eec *o);
void func_02021eec(Game_02021eec *o);
}

#pragma thumb on

static inline void Skip_02021eec(Game_02021eec *o, const List_02021eec *l)
{
    while (++o->f214 < Count_02021eec(l)) {
        if (func_02022270(o, l->tab[o->f214]->f50) != 4) {
            break;
        }
        if (!o->f1a4[o->f214]) {
            break;
        }
    }
}

void func_02021eec(Game_02021eec *o)
{
    BOOL ok;
    s32 idx;
    Player_02021eec *p;
    s32 m;
    s32 t;

    func_02022144(o, *(s32 *)(o->f8 + 0xb50));
    if (!o->f8[0xacc]) {
        idx = func_02020f90(&o->fc, o->f8);
        if (idx != -1) {
            p = o->fc.tab[idx];
            ok = TRUE;
            m = o->f22c;
            if (m != 0) {
                if (m == 4) {
                    if (idx != o->f214) {
                        ok = FALSE;
                    }
                } else {
                    t = p->f60;
                    if ((t == 2 && m != 1) || (t == 0 && m != 2) || (t == 1 && m != 3)) {
                        ok = FALSE;
                    }
                }
            }
            func_0205e118(ok ? 0x9dcfa1d2 : 0x330c48b6, 0, 0);
            func_0202112c(&o->fc, idx);
            if (ok) {
                o->f21c++;
                if (o->f22c == 4) {
                    Skip_02021eec(o, &o->fc);
                }
            }
            if (ok) {
                func_02020900(o->f8 + 0x7b4, 6, 10);
                func_02007690(*(void **)(data_027e006c + 0x4c));
                func_0200c45c(data_021145fc, 10, 2);
            } else {
                func_02020900(o->f8 + 0x7b4, 6, -5);
            }
        }
    }
    func_02021420(o);
    func_020215d0(o, 1);
    if (o->f8[0xacc]) {
        o->Finish();
        func_0202156c(o);
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
    }
    o->Update();
    if (o->f8[0xacc]) {
        func_020077bc(*(void **)(data_027e006c + 0x4c));
        if (func_02031f90(data_027e006c)) {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 1);
            func_0200c778(*(void **)(data_027e006c + 0x5c));
        } else {
            func_0200c688(*(void **)(data_027e006c + 0x5c), o->f8, 0);
            func_02021550(o);
            func_020214b0(o);
        }
    }
    o->Draw();
}
#pragma thumb reset
