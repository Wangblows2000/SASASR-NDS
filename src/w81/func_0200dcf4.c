// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Disp_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2(int, int);
    u8 pad4[0xe];
    u8 f12;
};

struct Fade_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(int);
    u8 pad4[0xc];
    s32 f10;
    s32 f14;
    u8 pad18[0xc];
    s32 f24;
};

struct Item_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(int);
};

struct Snd_0200dcf4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25(int);
};

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x4c];
    Item_0200dcf4 *tab[1][8];
} Sub_0200dcf4;

typedef struct {
    u8 pad0[0x10];
    Sub_0200dcf4 *f10;
    u8 pad14[0x7e];
    u8 f92;
    u8 pad93[9];
    s32 f9c;
    u32 fa0;
    s32 fa4;
    u8 pada8[8];
    Fade_0200dcf4 *fb0;
} UnkStruct_0200dcf4;

extern "C" {
extern void *data_027e018c;
extern u8 *data_027e006c;
extern u8 *data_027e0064;
extern u8 data_02118c0c[];
extern s32 *data_02114f18;
extern void *data_021151ec;
extern Disp_0200dcf4 *data_021151c4;
extern void *data_02114d7c;
extern s32 data_02114998;
extern s32 data_021149ac;
s32 func_02064b60(void *, u32);
void func_0200e054(UnkStruct_0200dcf4 *, s32);
void func_02007960(void *);
s32 func_02042fb8(void *);
void func_020075b4(void *);
void func_020075e0(void *);
s32 func_0203c8f8(void *);
void func_0203c8fc(void *, s32);
void *func_02043154(void *);
void func_0204290c(void *, s32);
s32 func_02042958(void *, s32);
void func_02042fcc(void *);
void func_0203d2dc(Fade_0200dcf4 *, s32);
void func_0203c2a8(Disp_0200dcf4 *, s32, s32, s32);
s32 func_02043014(void *, s32);
void func_0204007c(s32);
void func_02064ac0(void *, u32, u32, u32, s32, s32);
void func_0200d754(Sub_0200dcf4 *);
void func_0201fecc(void *, s32);
void func_020078fc(void *, s32);
Snd_0200dcf4 *func_0205e478(void);
void func_02016cdc(s32);
void func_020da5e8(void);

static inline void SetPos(Fade_0200dcf4 *f, s32 x, s32 y) {
    f->f10 = x;
    f->f14 = y;
}

static inline BOOL IsMode2(void) {
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

static inline BOOL CheckDone(void) {
    s32 *p = data_02114f18;
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (*p == 1) return TRUE;
    return FALSE;
}

void func_0200dcf4(UnkStruct_0200dcf4 *o, s32 flag) {
    BOOL ok;
    s32 v;
    Sub_0200dcf4 *p;
    int i;

    if (o->f9c == 1) {
        if (func_02064b60(data_02118c0c, 0x91081d04)) {
            func_0200e054(o, *(s32 *)(data_027e006c + 0x774));
            o->f92 = 1;
            func_02007960(*(void **)(data_027e006c + 0x4c));
            o->f9c = 2;
            o->fa0 = 0;
        }
    } else if (o->f9c == 2) {
        if (flag == 0) {
            data_027e006c[0x78d] = 0;
            if (func_02042fb8(data_027e018c) == 0) {
                func_020075b4(*(void **)(data_027e006c + 0x4c));
            }
            o->f9c = 3;
        }
    } else if (o->f9c == 3) {
        o->fa0++;
        ok = FALSE;
        if (func_02042fb8(data_027e018c)) {
            ok = TRUE;
        } else if (CheckDone()) {
            ok = TRUE;
        }
        func_0204290c(func_02043154(data_027e018c), 0xcf);
        if (func_02042958(func_02043154(data_027e018c), 0xcf) == 0) {
            ok = FALSE;
        } else {
            if (data_027e0064[0xbd0] != 0) {
                func_02042fcc(data_027e018c);
            }
            if (IsMode2()) {
                ok = FALSE;
                func_0203d2dc(o->fb0, 0);
                o->fb0->v6(0);
                SetPos(o->fb0, 0x80000, 0x120000);
                o->fb0->f24 = 0;
                o->fb0->v2();
                o->f9c = 5;
            }
        }
        if (ok) {
            if (func_02042fb8(data_027e018c) == 0) {
                func_020075e0(*(void **)(data_027e006c + 0x4c));
            }
            o->fa4 = 0;
            o->fa0 = 0;
            func_0203c2a8(data_021151c4, 0x7fff, 0x1f, 0x119a);
            data_021151c4->f12 = 1;
            o->f9c = 4;
        }
    } else if (o->f9c == 4) {
        BOOL ready = TRUE;
        data_021151c4->v2(1, 0);
        o->fa0++;
        if (data_027e0064[0xbd0] != 0) {
            ready = func_02043014(data_027e018c, 0);
        }
        if (o->fa0 >= 60 && ready) {
            func_0204007c(0);
            func_02064ac0(data_02118c0c, 0x91081d04, 0x48ad07d4, 0x797fa9cc, 0, 1);
            o->f92 = 0;
            if (o->f10 != NULL) {
                func_0200d754(o->f10);
            }
            func_0201fecc(data_02114d7c, 0);
            func_020078fc(*(void **)(data_027e006c + 0x4c), 1);
            func_0205e478()->v25(2);
            if (o->fa4 == 1) {
                func_02016cdc(3);
            } else {
                func_02016cdc(2);
                v = *(s32 *)(data_027e006c + 0x778);
                if (v == 15) {
                    data_02114998 = 8;
                } else if ((u32)v <= 1) {
                    data_02114998 = 5;
                } else if (func_02042fb8(data_027e018c)) {
                    data_02114998 = 3;
                } else {
                    data_02114998 = 1;
                }
                switch (func_02042fb8(data_027e018c)) {
                case 0:
                    data_021149ac = 0;
                    break;
                case 1:
                case 2:
                    data_021149ac = 1;
                    break;
                case 3:
                    data_021149ac = 2;
                    break;
                }
            }
            o->f9c = 0;
        }
    } else if (o->f9c == 5) {
        if (CheckDone()) {
            func_020da5e8();
        }
    }
    p = o->f10;
    if (p != NULL && o->f9c >= 2) {
        for (i = 0; i < 8; i++) {
            p->tab[p->f24][i]->v8(0x1000);
        }
    }
}
}

#pragma thumb reset
