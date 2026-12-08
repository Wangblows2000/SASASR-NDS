// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Snd_02008e88 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void Enable(s32);
};

struct Obj_02008e88 {
    u8 pad0[4];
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

struct UnkH_02008e88 {
    u8 pad0[0x4c];
    void *f4c;
};

struct UnkD_02008e88 {
    u8 pad0[0x10];
    u8 f10;
};

extern "C" {

extern void *data_027e018c;
extern void *data_02118ba8;
extern UnkH_02008e88 *data_027e006c;
extern UnkD_02008e88 *data_021151c4;

BOOL func_02042f34(void *);
s32 func_02042fb8(void *);
s32 func_020403c0(void);
void func_0205ee58(void *);
Snd_02008e88 *func_0205e478(void);
void func_0205e118(u32, s32, s32);
void func_020079b8(void *, s32);
void func_02031f70(void *, s32, s32);
void func_02007f5c(void *);
void func_02007960(void *, s32);
void func_02009300(Obj_02008e88 *);
void func_020373a8(void);
void func_0204007c(s32);
void func_02042fcc(void *);
void func_02008e88(Obj_02008e88 *o);

}

#pragma thumb on

void func_02008e88(Obj_02008e88 *o)
{
    s32 v;

    if (func_02042f34(data_027e018c)) {
        v = 4;
    } else {
        func_02042fb8(data_027e018c);
        v = 10;
    }
    o->f3c = v;
    switch (func_02042fb8(data_027e018c)) {
    case 0:
    default:
        v = 0;
        break;
    case 1:
    case 2:
        v = 1;
        break;
    case 3:
        v = 2;
        break;
    }
    o->f40 = v;
    o->f6 = func_020403c0() == 7 ? 1 : 0;
    func_0205ee58(data_02118ba8);
    func_0205e478()->Enable(1);
    func_0205e118(0x46987907, 0, 0);
    o->f4 = 0;
    o->f5 = 1;
    o->fc = func_02042fb8(data_027e018c);
    func_020079b8(data_027e006c->f4c, 0);
    func_02031f70(data_027e006c, 0, 0);
    func_02007f5c(data_027e006c->f4c);
    data_021151c4->f10 = 1;
    func_02007960(data_027e006c->f4c, 0);
    func_02009300(o);
    func_020373a8();
    o->f8 = 6;
    if (o->f6 == 0) {
        o->f8 = 0x78;
    }
    if (o->fc != 3) {
        func_0204007c(1);
        func_02042fcc(data_027e018c);
        o->f10 = 1;
    }
}

#pragma thumb reset
