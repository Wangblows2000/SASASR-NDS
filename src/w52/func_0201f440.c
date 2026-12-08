// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x78 - 0x14];
    void *f78;
} UnkRes_0201f440;

typedef struct {
    UnkStruct_Handle4 f0;
    const char *f4;
    void *f8;
    u32 fc;
    s32 f10;
    u8 f14;
    u8 pad15[3];
    s32 f18;
} UnkArg_0201f440;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0201f440 *f40;
    u8 pad44[0x50 - 0x44];
    UnkStruct_Handle4 f50;
    u8 f54;
    u8 pad55[3];
    s32 f58;
    u32 f5c;
    void *f60;
    s32 f64;
    void *f68;
} UnkStruct_0201f440;

extern "C" {

extern void *data_021145c4;
extern u32 data_021145cc;
extern void *data_027e0188;
extern char data_02104f8c[];
extern char data_02104f94[];

void func_0200ef1c(UnkStruct_0201f440 *);
void func_0200ef58(UnkStruct_0201f440 *);
char *func_020dac5c(char *d, const char *s);
char *func_020dad80(char *d, const char *s);
void *func_020383d0(UnkStruct_Handle4 a, char *b, u32 c, UnkStruct_Handle4 d, u8 e, u8 f);
UnkRes_0201f440 *func_02039478(void *);
void func_020051b0(void *, void *);
u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);
BOOL func_02005f1c(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void func_02039598(UnkRes_0201f440 *);
u32 func_020030d0(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d);
void func_02004c2c(void *, u32, s32, s32);
void func_02004bfc(void *, s32);
void *func_02004fac(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c);
void func_02039b7c(void *, UnkRes_0201f440 *, s32);

BOOL func_0201f440(UnkStruct_0201f440 *o, const UnkArg_0201f440 *a)
{
    char buf[0x100];
    void *r;

    func_0200ef1c(o);
    o->f50 = a->f0;
    o->f58 = a->f18;
    func_020dac5c(buf, a->f4);
    if (a->f8 == 0) {
        UnkStruct_Handle4 none0;
        none0.v = -1;
        r = func_020383d0(o->f50, buf, a->fc, none0, 0, 0);
        o->f40 = func_02039478(r);
        if (r != 0) {
            func_020051b0(data_021145c4, r);
        }
    } else {
        o->f40 = func_02039478(a->f8);
    }
    func_0200ef58(o);
    func_020dad80(buf, data_02104f8c);
    {
        UnkStruct_Handle4 h1;
        UnkStruct_Handle4 h2;
        UnkStruct_Handle4 none;
        h1.v = func_0203b000(&h1, buf);
        if (func_02005f1c(data_021145cc, o->f50, h1)) {
            func_02039598(o->f40);
            none.v = -1;
            h2.v = func_0203b000(&h2, buf);
            o->f5c = func_020030d0(o->f50, h2, none, 1);
            func_02004c2c(o->f40->f10, o->f5c, 0x1000, 0);
            func_02004bfc(o->f40->f10, o->f58);
        } else {
            o->f5c = 0;
        }
    }
    func_020dac5c(buf, a->f4);
    func_020dad80(buf, data_02104f94);
    {
        UnkStruct_Handle4 h3;
        UnkStruct_Handle4 h4;
        UnkStruct_Handle4 none;
        h3.v = func_0203b000(&h3, buf);
        if (func_02005f1c(data_021145cc, o->f50, h3)) {
            none.v = -1;
            h4.v = func_0203b000(&h4, buf);
            r = func_02004fac(o->f50, h4, none);
            o->f64 = 0;
            o->f60 = r;
            o->f68 = r;
            o->f40->f78 = &o->f64;
            o->f64 = o->f58;
        } else {
            o->f60 = 0;
        }
    }
    func_02039b7c(data_027e0188, o->f40, a->f10);
    o->f54 = a->f14;
    return TRUE;
}

}

#pragma thumb reset
