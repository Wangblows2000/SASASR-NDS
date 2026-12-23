// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Disp_02008f88 {
    virtual void v00();
    virtual void v01();
    virtual void Update(s32, s32);
    u8 pad4[0x10 - 4];
    u8 f10;
    u8 f11;
    u8 f12;
};

struct Obj_02008f88 {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 pad11[0x3c - 0x11];
    s32 f3c;
    s32 f40;
};

struct Pad_02008f88 {
    s32 f0;
    u8 pad4[0xc];
    s32 f10;
};

struct UnkH_02008f88 {
    u8 pad0[0x4c];
    void *f4c;
};

extern "C" {

extern u8 data_02118c0c[];
extern void *data_027e018c;
extern Disp_02008f88 *data_021151c4;
extern Pad_02008f88 *data_02114f18;
extern void *data_021151ec;
extern s32 data_02114998;
extern s32 data_021149ac;
extern u8 *data_02114d7c;
extern UnkH_02008f88 *data_027e006c;
extern void *data_02118ba8;

void func_02064b84(void *, u32, s32);
BOOL func_02064b60(void *, u32);
void func_02064c18(void *, u32, u32);
void func_02064bf8(void *, u32, void *);
void func_02064ba8(void *, u32, s32);
void func_02064ac0(void *, u32, u32, u32, s32, s32);
bool func_020372ac(void *); /* one-byte result: its spill store stays above the next loads, BOOL/s32 sinks below them */
BOOL func_0203c8f8(void *);
void func_0203c8fc(void *, s32);
s32 func_020403c0(void);
s32 func_020403cc(void);
void func_0205e118(u32, s32, s32);
s32 func_02042fb8(void *);
u8 *func_02042ec8(void *);
void func_0204007c(s32);
void func_02042fcc(void *);
void func_0201fecc(void *, s32);
void func_0203c2a8(void *, s32, s32, s32);
void func_02043b1c(void *);
s32 func_02043014(void *, s32);
void func_020078fc(void *, s32);
void func_0205ef24(void *);
void func_02016cdc(s32);
void func_02008f88(Obj_02008f88 *o);

}

#pragma thumb on

static inline s32 ChkA(Pad_02008f88 *p)
{
    s32 r;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
        r = 0;
    } else {
        return 0;
    }
    if (p->f0 == 1) {
        r = 1;
    }
    return r;
}

static inline s32 ChkB(Pad_02008f88 *p)
{
    s32 r;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
        r = 0;
    } else {
        return 0;
    }
    if (p->f10 == 1) {
        r = 1;
    }
    return r;
}

static inline void Fade_02008f88(Obj_02008f88 *o)
{
    data_02114d7c[0x34e] = 1;
    func_0201fecc(data_02114d7c, 1);
    o->f4 = 1;
    func_0203c2a8(data_021151c4, 0x7fff, 0x1f, 0x1800);
    data_021151c4->f12 = 1;
    if (data_027e018c != 0) {
        func_0204007c(1);
        if (func_02042fb8(data_027e018c) == 3 && o->f10 == 0) {
            func_02043b1c(func_02042ec8(data_027e018c));
        } else {
            func_02042fcc(data_027e018c);
            o->f10 = 1;
        }
    }
}

void func_02008f88(Obj_02008f88 *o)
{
    if (o->f8 > 0) {
        o->f8--;
        if (o->f6 == 0 && o->f8 == 0) {
            func_02064b84(data_02118c0c, 0x84aba7e8, 1);
            func_02064b84(data_02118c0c, 0xa1572318, 1);
        }
    }
    if (o->f0 == 1 && func_02064b60(data_02118c0c, 0x4835d131)) {
        o->f0 = 2;
    } else if (o->f0 == 5 && func_02064b60(data_02118c0c, 0x4835d131) && data_021151c4->f11 == 0) {
        o->f0 = 0;
        func_02064c18(data_02118c0c, 0x9cfb0031, 0x8e57a80f);
        func_02064bf8(data_02118c0c, 0x522b6cb5, 0);
    }
    if (o->f5 == 0) {
        return;
    }
    {
    bool any = func_020372ac(data_02114f18);
    s32 a = ChkA(data_02114f18);
    s32 b = ChkB(data_02114f18);
    if (o->f8 != 0) {
        any = 0;
        a = 0;
        b = 0;
    }
    if (o->f0 == 2 && func_020403c0() != 7) {
        if (a || b || any) {
            func_0205e118(0x46987907, 0, 0);
            data_02114998 = o->f3c;
            data_021149ac = o->f40;
            if (func_02042fb8(data_027e018c) == 3 && func_020403cc() && func_02042ec8(data_027e018c)[0x31b6]) {
                func_02064c18(data_02118c0c, 0x9cfb0031, 0x209d78dc);
                func_02064c18(data_02118c0c, 0xed65f608, 0xefd9e60d);
                func_02064ba8(data_02118c0c, 0x84aba7e8, 1);
                func_02064ba8(data_02118c0c, 0xa1572318, 1);
                func_02064ba8(data_02118c0c, 0x4dc048d1, 1);
                func_02064ba8(data_02118c0c, 0x5d6fa064, 1);
                func_0204007c(1);
                func_02042fcc(data_027e018c);
                o->f0 = 3;
            } else {
                Fade_02008f88(o);
                func_02064ac0(data_02118c0c, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
                o->f0 = 5;
            }
        }
    } else if (o->f0 == 3) {
        if (func_02043014(data_027e018c, 0)) {
            func_02064c18(data_02118c0c, 0x9cfb0031, 0xca9d0120);
            func_02064b84(data_02118c0c, 0x84aba7e8, 1);
            func_02064b84(data_02118c0c, 0xa1572318, 1);
            func_02064c18(data_02118c0c, 0x84aba7e8, 0xa0fa5ea4);
            func_0204007c(0);
            o->f8 = 10;
            o->f0 = 4;
        }
    } else if (o->f0 == 4 && a) {
        Fade_02008f88(o);
        func_02064ac0(data_02118c0c, 0x4835d131, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
        o->f0 = 5;
    }
    if (o->f0 == 0 && (o->f10 ? func_02043014(data_027e018c, 0) : 1)) {
        func_020078fc(data_027e006c->f4c, 0);
        func_0204007c(0);
        func_0205ef24(data_02118ba8);
        o->f5 = 0;
        func_02016cdc(2);
    }
    }
    data_021151c4->Update(1, 0);
}

#pragma thumb reset
