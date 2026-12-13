#include <nitro/types.h>

typedef struct {
    u32 f0;
    u16 f4;
    u8 pad6[2];
    u32 f8;
    u16 fc;
    u16 fe;
    u16 f10;
    u8 pad12[6];
    u16 f18;
    u8 pad1a[0x32 - 0x1a];
    u16 f32;
    u16 f34;
    u16 f36;
} UnkParam_0204783c;

typedef struct {
    u8 pad0[0x38];
    u16 f38;
} UnkInfo_0204783c;

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
    u8 pad14[0x3190 - 0x14];
    void *f3190;
    u8 pad3194[0x31a8 - 0x3194];
    u32 f31a8;
    s32 f31ac;
    u32 f31b0;
    u32 f31b4;
    u8 pad31b8[0x31c4 - 0x31b8];
    u32 f31c4;
    u32 f31c8;
    UnkParam_0204783c *f31cc;
    u8 pad31d0[0x31d6 - 0x31d0];
    u8 f31d6;
    u8 pad31d7[0x31dc - 0x31d7];
    UnkInfo_0204783c *f31dc;
} UnkObj_0204783c;

s32 func_020deb58(u32 a, void *cb, s32 b);
void func_02040444(u32 q, s32 v);
void func_02043608(UnkObj_0204783c *o, s32 a);
s32 func_020de874(void);
void func_020d86f4(void);
void func_02047af0(UnkObj_0204783c *o);
s32 func_020dfda0(void *cb, s32 a, s32 b, u16 c, s32 d);
u16 func_020dea4c(void);
u16 func_020de8f0(void);
void func_0204053c(void *p);
s32 func_020434ac(UnkObj_0204783c *o);
s32 func_020debf4(void *cb, UnkParam_0204783c *p);
s32 func_020decf0(void *cb);
void func_02047710(void);
void func_02047778(void);
void func_02047a80(void);
void func_02047adc(void);

#pragma thumb on

void func_0204783c(UnkObj_0204783c *o, BOOL a1, u16 a2)
{
    s32 r;
    BOOL ok;
    s32 m;

    o->f10 = 5;
    r = func_020deb58(o->f31c4, func_02047710, 2);
    if (r != 2) {
        if (o->f31a8 == 0) {
            switch (r) {
            case 0:
            case 2:
            case 5:
            case 7:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            default:
                func_02040444(o->fc, 0xf);
                o->f31a8 = r;
                break;
            }
        }
        o->f10 = 1;
        func_02040444(o->fc, 0);
        ok = FALSE;
    } else {
        ok = TRUE;
        func_02043608(o, 1);
        if (o->f31a8 != 0) {
            o->f10 = ok;
            func_02040444(o->fc, 0);
            ok = FALSE;
        }
    }
    if (!ok) {
        return;
    }
    r = func_020de874();
    if (r == 0x8000) {
        func_020d86f4();
    }
    if (r == 0) {
        o->f10 = 9;
        func_02047af0(o);
        ok = FALSE;
    } else {
        o->f31d6 = 1;
        o->f31ac = 0;
        o->f31b0 = 0;
        o->f31b4 = 0x65;
        m = func_020de874();
        while (o->f31ac < 16 && !((1 << o->f31ac) & m)) {
            o->f31ac++;
        }
        o->f31ac++;
        func_020dfda0(func_02047778, 3, 0x11, o->f31ac, 0x1e);
        ok = TRUE;
        func_02043608(o, 1);
    }
    if (!ok) {
        return;
    }
    o->f31cc->f0 = o->f31c8;
    o->f31cc->f4 = 0x70;
    o->f31cc->f8 = 0x008002d2;
    if (o->f31dc != 0) {
        o->f31cc->fc = o->f31dc->f38 + 1;
    } else {
        o->f31cc->fc = func_020dea4c();
    }
    o->f31cc->fe = 1;
    o->f31cc->f10 = a2 - 1;
    o->f31cc->f32 = o->f31b0;
    o->f31cc->f18 = func_020de8f0();
    o->f31cc->f34 = 0x160;
    o->f31cc->f36 = 0x58;
    o->f10 = 10;
    if (o->f3190 != 0) {
        func_0204053c(o->f3190);
    }
    if (a1 && func_020434ac(o) == 10) {
        o->f10 = 5;
        func_020debf4(func_02047a80, o->f31cc);
        func_02043608(o, 1);
        r = func_020decf0(func_02047adc);
        if (r != 2) {
            if (o->f31a8 == 0) {
                switch (r) {
                case 0:
                case 2:
                case 5:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    break;
                default:
                    func_02040444(o->fc, 0xf);
                    o->f31a8 = r;
                    break;
                }
            }
            o->f10 = 9;
            func_02047af0(o);
        }
    }
}

#pragma thumb reset
