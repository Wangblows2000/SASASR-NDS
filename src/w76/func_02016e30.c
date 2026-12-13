#include <nitro/types.h>

typedef struct { u32 v; } Hash_02016e30;
typedef struct { u8 pad0[0x28]; void *f28; } Mgr_02016e30;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u32 f4;
    u8 pad8[8];
    u32 f10;
    u8 pad14[4];
    u32 f18;
} State_02016e30;
typedef struct { u32 f0; u32 f4; u8 pad8[0x14]; } Sub_02016e30;
typedef struct { Sub_02016e30 a; Sub_02016e30 b; } Pair_02016e30;
typedef struct { u32 f0; u8 f4; u8 pad5[3]; Sub_02016e30 a; Sub_02016e30 b; } Obj_02016e30;
typedef struct { u8 pad0[0x12]; u8 f12; } Snd_02016e30;
typedef struct { u8 pad0[0x20]; u8 f20; } Flag_02016e30;

extern Mgr_02016e30 *data_027e018c;
extern State_02016e30 data_02114994;
extern u8 data_02114f5d;
extern u8 data_021041c0[];
extern Snd_02016e30 *data_021151c4;
extern void *data_027e0098;
extern void *data_02118478;
extern Pair_02016e30 *data_0211847c;
extern void *data_02115168;
extern Flag_02016e30 *data_02114d7c;
extern void *data_02114604;
extern void *data_02115114;
extern char data_02104170[];
extern void *data_021145cc;
extern char data_02104180[];
extern void *data_02114600;
extern char data_0210419c[];
extern char data_021041a8[];
extern void *data_027e0068;
extern void *data_027e006c;
extern Obj_02016e30 *data_02114ed0;

void func_020c6738(s32 a);
void func_02016cc0(void);
void func_0203c938(void);
void func_02043124(Mgr_02016e30 *m);
void func_020435c4(void *p, s32 a);
void func_02016c84(void);
void func_0205df18(void *p);
void func_0203c2a8(void *p, s32 a, s32 b, s32 c);
void func_02038ff8(void *p, s32 a);
void func_02037fe0(s32 a);
void *func_02038328(u32 size);
void *func_0204a19c(void *p);
void func_0203aef8(void *p);
void func_0204ad64(void *p);
void func_0203b0dc(void *p);
void func_0203b2e0(void *p, s32 a);
void func_02037ff8(void);
void func_0203fec4(void);
void func_02016ca4(void);
void func_0203903c(void *p);
void *func_02042f34(Mgr_02016e30 *m);
void func_020cc614(s32 a);
void func_02017ec8(void);
BOOL func_02042fb8(Mgr_02016e30 *m);
void *func_0200e114(void *p);
void *func_020393e0(void *p);
u32 func_0203b000(Hash_02016e30 *h, const char *s);
void func_02005810(void *a, Hash_02016e30 h, const char *s);
void *func_0200c834(void *p);
void *func_0201f274(void *p);
void *func_0202fcf0(void *p);
void func_0203228c(void *p);
void func_02030384(void *p);
void func_020c0904(void);
void func_020c0970(void);
void func_02039328(void *p);
void func_020373d8(s32 a);
void func_02038008(s32 a, s32 b, s32 c, s32 d);

#pragma thumb on

static inline void SubInit_02016e30(Sub_02016e30 *s) {
    s->f0 = 0;
    s->f4 = 0;
    func_0203aef8(s);
}

static inline BOOL IsMode2_02016e30(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_02016e30(s32 mode) {
    void *p;
    Hash_02016e30 h2;
    Hash_02016e30 h1;

    switch (mode) {
    case 0:
        break;
    case 1:
        func_020c6738(0);
        func_02016cc0();
        func_0203c938();
        data_02114994.f10 = 2;
        data_02114994.f2 = 1;
        data_02114994.f4 = 1;
        data_02114994.f18 = 0;
        break;
    case 2: {
        Pair_02016e30 *pair;
        if (data_027e018c != NULL) {
            func_02043124(data_027e018c);
        }
        if (data_027e018c->f28 != NULL) {
            func_020435c4(data_027e018c->f28, 1);
        }
        func_02016c84();
        data_02114f5d = 1;
        func_0205df18(data_021041c0);
        data_02114f5d = 0;
        data_021151c4->f12 = 1;
        func_0203c2a8(data_021151c4, 0x7fff, 0, 0x1000);
        func_02038ff8(data_027e0098, 0);
        func_02037fe0(2);
        p = func_02038328(0x950);
        if (p != NULL) p = func_0204a19c(p);
        data_02118478 = p;
        pair = func_02038328(0x38);
        if (pair != NULL) {
            SubInit_02016e30(&pair->a);
            SubInit_02016e30(&pair->b);
        }
        data_0211847c = pair;
        func_0204ad64(pair);
        func_0203b0dc(data_02115168);
        func_0203b2e0(data_02115168, 0);
        func_02037ff8();
        if (data_027e018c->f28 != NULL) {
            func_020435c4(data_027e018c->f28, 0);
        }
        break;
    }
    case 3: {
        Obj_02016e30 *obj;
        BOOL shown;
        data_02114d7c->f20 = 0;
        if (data_027e018c->f28 != NULL) {
            func_020435c4(data_027e018c->f28, 1);
        }
        func_0203fec4();
        func_02016ca4();
        func_02037fe0(1);
        func_0203903c(data_027e0098);
        shown = FALSE;
        if (IsMode2_02016e30() || func_02042f34(data_027e018c) != NULL) {
            func_020cc614(-1);
            func_02017ec8();
            shown = TRUE;
        }
        if (func_02042fb8(data_027e018c)) {
            p = func_02038328(0x14);
            if (p != NULL) p = func_0200e114(p);
            data_02114604 = p;
        }
        p = func_02038328(0x10);
        if (p != NULL) p = func_020393e0(p);
        data_02115114 = p;
        h1.v = func_0203b000(&h1, data_02104170);
        func_02005810(data_021145cc, h1, data_02104180);
        p = func_02038328(0x28);
        if (p != NULL) p = func_0200c834(p);
        data_02114600 = p;
        h2.v = func_0203b000(&h2, data_0210419c);
        func_02005810(data_021145cc, h2, data_021041a8);
        p = func_02038328(0x84);
        if (p != NULL) p = func_0201f274(p);
        data_027e0068 = p;
        p = func_02038328(0x894);
        if (p != NULL) p = func_0202fcf0(p);
        data_027e006c = p;
        obj = func_02038328(0x40);
        if (obj != NULL) {
            SubInit_02016e30(&obj->a);
            SubInit_02016e30(&obj->b);
            obj->f0 = 0;
            obj->f4 = 0;
        }
        data_02114ed0 = obj;
        func_0203228c(obj);
        func_02030384(data_027e006c);
        func_02037ff8();
        func_020c0904();
        func_020c0970();
        func_02039328(data_027e0098);
        if (data_027e018c->f28 != NULL) {
            func_020435c4(data_027e018c->f28, 0);
        }
        if (shown) {
            func_020cc614(2);
        }
        break;
    }
    }
    func_020373d8(0);
    func_02038008(0, 3, 0, 0);
}

#pragma thumb reset
