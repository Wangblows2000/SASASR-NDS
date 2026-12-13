// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkSnd_02008334 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void SetPaused(BOOL on);
};

typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    s32 f14;
    s32 f18;
    u32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    u8 f34;
} UnkObj_02008334;

typedef struct {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x778 - 0x50];
    s32 f778;
} UnkG6c_02008334;

typedef struct {
    u8 pad0[0x338];
    s32 f338;
} UnkD7c_02008334;

extern "C" {
extern u8 data_02118c0c[];
extern void *data_02118ba8;
extern u8 *data_027e0064;
extern UnkD7c_02008334 *data_02114d7c;
extern void *data_027e018c;
extern UnkG6c_02008334 *data_027e006c;

void func_0205ee58(void *);
UnkSnd_02008334 *func_0205e478(void);
void func_0205e118(u32, s32, s32);
void func_02064b84(void *, u32, s32);
void func_02064ba8(void *, u32, s32);
void func_02064ac0(void *, u32, u32, u32, s32, s32);
void func_02064c18(void *, u32, u32);
s32 func_02042fb8(void *);
void func_02007960(void *, s32);
void func_020373d8(s32);
void func_02008334(UnkObj_02008334 *o, s32 a1, u8 a2);
}

#pragma thumb on

static inline BOOL IsMode2_02008334(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

void func_02008334(UnkObj_02008334 *o, s32 a1, u8 a2)
{
    o->f34 = a2;
    o->f11 = 0;
    o->f18 = 0;
    o->f30 = a1;
    o->f10 = 1;
    if (o->f34 == 0) {
        func_0205ee58(data_02118ba8);
        func_0205e478()->SetPaused(TRUE);
    }
    func_0205e118(0x46987907, 0, 0);
    if (IsMode2_02008334()) {
        o->f1c = 0x9bd5b581;
        o->f20 = 1;
        o->f24 = 0;
    } else {
        switch (*(s32 *)(data_027e0064 + 0xb08)) {
        case 0:
            if (data_02114d7c->f338 == 4) {
                o->f1c = 0x9bd5b581;
                o->f20 = 2;
                o->f24 = 0;
                o->f28 = 1;
                break;
            }
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            o->f1c = 0x6abd0467;
            o->f20 = 3;
            o->f24 = 0;
            o->f28 = 2;
            o->f2c = 1;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            if (func_02042fb8(data_027e018c) == 3) {
                o->f1c = 0x6abd0467;
                o->f20 = 3;
                o->f24 = 0;
                o->f28 = 1;
                o->f2c = 3;
            } else {
                o->f1c = 0x9bd5b581;
                o->f20 = 2;
                o->f24 = 0;
                o->f28 = 1;
            }
            break;
        case 16:
            o->f1c = 0x9bd5b581;
            o->f20 = 2;
            o->f24 = 0;
            o->f28 = 1;
            break;
        }
    }
    func_02064b84(data_02118c0c, 0x87b8f6a8, 1);
    func_02064ac0(data_02118c0c, 0x87b8f6a8, 0x87ea5032, 0xd5af5591, 0, 1);
    switch (data_027e006c->f778) {
    case 0:
    case 15:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0x00cbb147);
        func_02064c18(data_02118c0c, 0x4c1f0774, 0x00cbb147);
        func_02064c18(data_02118c0c, 0xbd1c2a1d, 0x5c0b0281);
        break;
    case 12:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0x00cbb147);
        func_02064c18(data_02118c0c, 0x272c51a4, 0x8482f001);
        func_02064c18(data_02118c0c, 0x4c1f0774, 0x00cbb147);
        func_02064c18(data_02118c0c, 0xbd1c2a1d, 0x8482f001);
        func_02064c18(data_02118c0c, 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 13:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0x8eeaa7ce);
        func_02064c18(data_02118c0c, 0x272c51a4, 0x8482f001);
        func_02064c18(data_02118c0c, 0x4c1f0774, 0x8eeaa7ce);
        func_02064c18(data_02118c0c, 0xbd1c2a1d, 0x8482f001);
        func_02064c18(data_02118c0c, 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 14:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0x9ab799e3);
        func_02064c18(data_02118c0c, 0x272c51a4, 0x8482f001);
        func_02064c18(data_02118c0c, 0x4c1f0774, 0x9ab799e3);
        func_02064c18(data_02118c0c, 0xbd1c2a1d, 0x8482f001);
        func_02064c18(data_02118c0c, 0xe57d1dc2, 0x3bfcbe65);
        break;
    case 1:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0x4f434424);
        func_02064c18(data_02118c0c, 0x4c1f0774, 0x4f434424);
        func_02064c18(data_02118c0c, 0xbd1c2a1d, 0x8b60eb8f);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0xa0eee2f1);
        func_02064c18(data_02118c0c, 0x4c1f0774, 0xa0eee2f1);
        func_02064c18(data_02118c0c, 0xbd1c2a1d, 0x9c025557);
        func_02064c18(data_02118c0c, 0xe57d1dc2, 0x297b0cb6);
        break;
    case 16:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0xe7f22f1f);
        func_02064c18(data_02118c0c, 0x272c51a4, 0x8482f001);
        break;
    default:
        func_02064c18(data_02118c0c, 0xb3c0f266, 0x00cbb147);
        func_02064c18(data_02118c0c, 0x4c1f0774, 0x00cbb147);
        func_02064c18(data_02118c0c, 0xbd1c2a1d, 0x5c0b0281);
        break;
    }
    func_02007960(data_027e006c->f4c, 0);
    func_02064b84(data_02118c0c, o->f1c, 1);
    if (IsMode2_02008334())
        func_02064ba8(data_02118c0c, 0xee287c7a, 1);
    if (o->f20 == 1 || o->f20 == 2)
        func_02064ac0(data_02118c0c, o->f1c, 0x87ea5032, 0xd5af5591, 0, 1);
    else if (o->f20 == 3)
        func_02064ac0(data_02118c0c, o->f1c, 0x87ea5032, 0x10c9c71a, 0, 1);
    o->f0 = 1;
    o->f8 = func_02042fb8(data_027e018c);
    o->fc = 0;
    func_020373d8(1);
    o->f14 = 6;
}

#pragma thumb reset
