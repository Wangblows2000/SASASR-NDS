#include <nitro/types.h>

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
    u16 fa;
} UnkMsg_0204695c;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x31a8 - 0x14];
    u32 f31a8;
    u8 pad31ac[0x31b4 - 0x31ac];
    u32 f31b4;
    u32 f31b8;
    u8 pad31bc[0x3f04 - 0x31bc];
    u32 f3f04;
    u8 pad3f08[0x3f12 - 0x3f08];
    u8 f3f12;
    u8 f3f13;
} UnkObj_0204695c;

void func_02041254(s32 a);
void func_02040444(u32 q, s32 v);
s32 func_020de764(void);
s32 func_020de71c(void);
void func_020d86f4(void);
s32 func_020df0e8(void *cb, u32 a, u16 b, u32 c, u16 d, s32 e);
void func_02042244(void *g);
void func_02046b08(void);

#pragma thumb on

static inline BOOL IsMode2_0204695c(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_0204695c(UnkObj_0204695c *o, UnkMsg_0204695c *m)
{
    u16 t;
    s32 a;
    s32 b;

    if (m->f8 != 6 || m->f2 != 1) {
        t = m->f2;
        if (o->f31a8 == 0) {
        switch (t) {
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
            if (IsMode2_0204695c()) {
                func_02041254(0);
            }
            func_02040444(o->fc, 0xf);
            o->f31a8 = t;
            break;
        }
        }
    }
    switch (m->f8) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    case 6:
        if (m->f2 == 0xb || m->f2 == 0xc || m->f2 == 1) {
            o->f3f13 = 1;
            func_02040444(o->fc, 5);
        }
        break;
    case 7:
        if (m->f2 == 0xc) {
            o->f3f13 = 1;
            func_02040444(o->fc, 5);
            break;
        }
        o->f3f04 = m->fa;
        a = func_020de764();
        b = func_020de71c();
        if (a >= 0x400) {
            func_020d86f4();
        }
        if (b >= 0x400) {
            func_020d86f4();
        }
        if (func_020df0e8(func_02046b08, o->f31b4, a, o->f31b8, b, 1) != 2) {
            o->f3f13 = 1;
            func_02040444(o->fc, 5);
        }
        break;
    case 9:
        if (IsMode2_0204695c()) {
            func_02041254(0);
        }
        o->f3f12 = 1;
        o->f10 = 8;
        func_02042244(o->f4);
        break;
    case 0x1a:
        if (IsMode2_0204695c()) {
            func_02041254(0);
        }
        o->f3f12 = 1;
        o->f10 = 8;
        func_02042244(o->f4);
        break;
    }
}

#pragma thumb reset
