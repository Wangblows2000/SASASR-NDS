// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    s32 f14;
    s32 f18;
    u32 f1c;
    s32 f20;
    s32 f24[4];
} Obj_02008648;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[0x18];
    s32 f2c;
    s32 f30;
} Pad_02008648;

typedef struct {
    void **vt;
} VObj_02008648;

typedef struct {
    void **vt;
    u8 pad4[0xd];
    u8 f11;
} Disp_02008648;

typedef struct {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x10];
    VObj_02008648 *f60;
} Game_02008648;

extern "C" {
extern u8 data_02118c0c[];
extern void *data_021151ec;
extern Pad_02008648 *data_02114f18;
extern void *data_027e018c;
extern u32 data_020ec29c[];
extern Disp_02008648 *data_021151c4;
extern void *data_02118ba8;
extern Game_02008648 *data_027e006c;
extern u8 *data_027e0064;

BOOL func_02064b60(void *, u32);
void func_02064b84(void *, u32, s32);
void func_02064ba8(void *, u32, s32);
void func_02064aa0(void *, u32, u32, s32);
void func_02064ac0(void *, u32, u32, u32, s32, s32);
void func_02064c18(void *, u32, u32);
BOOL func_0203c8f8(void *);
void func_0203c8fc(void *, s32);
BOOL func_020372ac(Pad_02008648 *);
BOOL func_02043014(void *, s32);
void func_0205e118(u32, s32, s32);
void func_02008c00(Obj_02008648 *);
void func_02008cc4(Obj_02008648 *, BOOL);
void func_02042fcc(void *);
void func_0204007c(s32);
void func_02042ec8(void *);
void func_02043b1c(void);
s32 func_02042fb8(void *);
void func_020078fc(void *, s32);
void func_0205ef24(void *);
VObj_02008648 *func_0205e478(void);
void func_020373d8(s32);
void func_02016cdc(s32);
void func_02008648(Obj_02008648 *o);
}

#pragma thumb on
#pragma opt_propagation off

static inline BOOL IsMode2_02008648(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

/* The bool (not BOOL) result matters: it fixes where the FALSE store of `left` is scheduled. */
static inline bool ChkLeft_02008648(Pad_02008648 *p)
{
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p->f2c == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkRight_02008648(Pad_02008648 *p)
{
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p->f30 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkA_02008648(Pad_02008648 *p)
{
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p->f0 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline bool ChkB_02008648(Pad_02008648 *p)
{
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p->f10 == 1) {
        return TRUE;
    }
    return FALSE;
}

void func_02008648(Obj_02008648 *o)
{
    BOOL touch;
    BOOL left;
    Pad_02008648 *pa;
    Pad_02008648 *pb;
    BOOL right;
    BOOL a;
    BOOL b;
    s32 v;
    u32 i;

    if (o->f14 > 0) {
        o->f14--;
    }
    if (o->f0 == 1 && func_02064b60(data_02118c0c, o->f1c)) {
        func_02064b84(data_02118c0c, 0x32fbc2cf, 1);
        func_02064aa0(data_02118c0c, 0x32fbc2cf, data_020ec29c[o->f18], 1);
        o->f0 = 2;
    } else if (o->f0 == 3 && func_02064b60(data_02118c0c, o->f1c)) {
        o->f0 = 0;
    }
    if (o->f4 == 1 && func_02064b60(data_02118c0c, 0x4835d131)) {
        o->f4 = 2;
    } else if (o->f4 == 3 && func_02064b60(data_02118c0c, 0x4835d131)) {
        o->f4 = 0;
    }
    if (o->f10 == 0) {
        return;
    }
    left = ChkLeft_02008648(data_02114f18);
    right = ChkRight_02008648(data_02114f18);
    touch = func_020372ac(data_02114f18);
    pa = data_02114f18;
    a = ChkA_02008648(pa);
    pb = data_02114f18;
    b = ChkB_02008648(pb);

    if (o->fc != 0 && o->fc != 3) {
        switch (o->fc) {
        case 1:
            if (o->f24[o->f18] == 3) {
                o->fc = 3;
            } else if (func_02043014(data_027e018c, 0)) {
                o->fc = 3;
                if (o->f8 == 3) {
                    func_02064c18(data_02118c0c, 0x9cfb0031, 0xca9d0120);
                    func_02064b84(data_02118c0c, 0x84aba7e8, 1);
                    func_02064b84(data_02118c0c, 0xa1572318, 1);
                    func_02064c18(data_02118c0c, 0x84aba7e8, 0xa0fa5ea4);
                    func_02064ba8(data_02118c0c, 0x4dc048d1, 1);
                    func_02064ba8(data_02118c0c, 0x5d6fa064, 1);
                    o->fc = 2;
                }
            }
            break;
        case 2:
            if (ChkA_02008648(data_02114f18)) {
                o->fc = 3;
            }
            break;
        case 3:
            break;
        }
        if (o->fc == 3) {
            func_02008cc4(o, 0);
        }
    } else if (o->f4 == 2) {
        if (a || b) {
            func_0205e118(0x46987907, 0, 0);
            func_02008c00(o);
            o->fc = 1;
            if (o->f24[o->f18] != 3) {
                func_02042fcc(data_027e018c);
                func_0204007c(1);
                if (o->f8 == 3) {
                    func_02064c18(data_02118c0c, 0x9cfb0031, 0x209d78dc);
                    func_02064ba8(data_02118c0c, 0x84aba7e8, 1);
                    func_02064ba8(data_02118c0c, 0xa1572318, 1);
                    func_02064ba8(data_02118c0c, 0x4dc048d1, 1);
                    func_02064ba8(data_02118c0c, 0x5d6fa064, 1);
                }
            } else {
                func_02042ec8(data_027e018c);
                func_02043b1c();
                func_0204007c(1);
            }
        } else if (touch) {
            func_0205e118(0x9fb7a417, 0, 0);
            func_02064ac0(data_02118c0c, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
            o->f4 = 3;
            if (o->f11 == 0) {
                func_02064b84(data_02118c0c, o->f1c, 1);
                if (IsMode2_02008648()) {
                    func_02064ba8(data_02118c0c, 0xee287c7a, 1);
                }
                if ((u32)(o->f20 - 1) <= 1) {
                    func_02064ac0(data_02118c0c, o->f1c, 0x87ea5032, 0xd5af5591, 0, 1);
                } else if (o->f20 == 3) {
                    func_02064ac0(data_02118c0c, o->f1c, 0x87ea5032, 0x10c9c71a, 0, 1);
                }
                o->f0 = 1;
                o->f8 = func_02042fb8(data_027e018c);
                o->fc = 0;
            }
        }
    } else if (o->f0 == 2 && o->f14 == 0) {
        if (left && o->f18 > 0) {
            func_0205e118(0xfb699f5a, 0, 0);
            o->f18--;
            func_02064aa0(data_02118c0c, 0x32fbc2cf, data_020ec29c[o->f18], 1);
        } else if (right && o->f18 < o->f20 - 1) {
            func_0205e118(0xfb699f5a, 0, 0);
            o->f18++;
            func_02064aa0(data_02118c0c, 0x32fbc2cf, data_020ec29c[o->f18], 1);
        } else if (b || touch) {
            func_0205e118(0x9fb7a417, 0, 0);
            i = 0;
            do {
                if (o->f24[i] == 0) {
                    o->f18 = i;
                    break;
                }
                i++;
            } while (i < 4);
            func_02008cc4(o, 0);
        }
        if (a) {
            func_0205e118(0x46987907, 0, 0);
{
                s32 ofs = o->f18 * 4;
                s32 *p = o->f24;
                p = (s32 *)((u8 *)p + ofs);
                v = *p;
            }
            if (v == 1 || v == 3) {
                if (o->f8 == 3 && v == 1) {
                    func_02064c18(data_02118c0c, 0x9cfb0031, 0x04903a60);
                } else {
                    func_02064c18(data_02118c0c, 0x9cfb0031, 0x8e57a80f);
                }
                func_02064b84(data_02118c0c, 0x4835d131, 1);
                func_02064ac0(data_02118c0c, 0x4835d131, 0x87ea5032, 0xd5af5591, 0, 1);
                o->f4 = 1;
                func_02064ba8(data_02118c0c, 0x32fbc2cf, 1);
                if ((u32)(o->f20 - 1) <= 1) {
                    func_02064ac0(data_02118c0c, o->f1c, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
                } else if (o->f20 == 3) {
                    func_02064ac0(data_02118c0c, o->f1c, 0xcf96ea4e, 0x01866cd1, 0, 1);
                }
                o->f0 = 3;
            } else {
                func_02008cc4(o, 0);
            }
        }
    }

    if (o->f11 != 0 && o->f0 == 0 && o->f4 == 0) {
        func_020078fc(data_027e006c->f4c, 0);
        if (func_02064b60(data_02118c0c, o->f1c) && data_021151c4->f11 == 0) {
            func_0204007c(0);
            func_0205ef24(data_02118ba8);
            o->f11 = 0;
            o->f10 = 0;
            switch (o->f24[o->f18]) {
            case 0: {
                VObj_02008648 *s = func_0205e478();
                ((void (*)(VObj_02008648 *, s32))s->vt[28])(s, 0);
                func_020373d8(0);
                break;
            }
            case 2:
                ((void (*)(VObj_02008648 *))data_027e006c->f60->vt[29])(data_027e006c->f60);
                func_02016cdc(3);
                break;
            case 1:
            case 3:
                data_027e0064[0xbd1] = 1;
                ((void (*)(VObj_02008648 *))data_027e006c->f60->vt[29])(data_027e006c->f60);
                func_02016cdc(2);
                break;
            }
        }
    }
    ((void (*)(Disp_02008648 *, s32, s32))data_021151c4->vt[2])(data_021151c4, 1, 0);
}

#pragma thumb reset
