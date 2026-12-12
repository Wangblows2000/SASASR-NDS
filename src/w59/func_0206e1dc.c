#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xb];
    u8 mode : 4;
    u8 rest : 4;
} UnkSub_0206e1dc;

typedef struct {
    u8 pad0[0xa];
    u16 fa;
    u8 fc;
    u8 pad0d[0x36 - 0xd];
    u16 f36;
} UnkObj_0206e1dc;

typedef struct {
    u8 mode : 4;
    u8 rest : 4;
} UnkEnt_0206e1dc;

void *func_0206f1cc(s32 id);
s32 func_0206f250(void);
void func_02070228(u16 x);
s32 func_0206e36c(UnkObj_0206e1dc *o, u8 a, u8 *e);
s32 func_0206e3c4(UnkObj_0206e1dc *o, u8 *c);
void *func_0206e43c(s32 r, UnkObj_0206e1dc *o, u8 a, u8 *c);
void func_0206e614(void *p, u8 *c);

void func_0206e1dc(UnkObj_0206e1dc *o) {
    s32 r = -1;
    u8 *c = (u8 *)func_0206f1cc(0x10);
    u8 a;
    ((UnkSub_0206e1dc *)func_0206f1cc(1))->mode = 1;
    switch (func_0206f250()) {
    case 3:
        a = c[0xd11];
        if (o->fa == 0 || o->fc == 0) {
            func_02070228(o->f36);
        } else if (o->fa == 1 && o->fc == 0x20) {
            func_02070228(o->f36);
            r = func_0206e36c(o, c[0xd10], c + 0x300);
        } else {
            r = func_0206e36c(o, c[0xd10], c + 0x300);
        }
        break;
    case 4:
        a = (u8)(*(u16 *)(c + c[0xd0f] * 0xc0 + 0x4a6) - 1);
        r = func_0206e3c4(o, c);
        if (r >= 0) {
            (c + 0x447)[c[0xd0f] * 4] |= 0x80;
        }
        break;
    case 5:
        a = c[0xd11];
        r = func_0206e36c(o, 1, (c + 0x300) + c[0xd0f] * 0x24);
        if (r >= 0) {
            ((UnkEnt_0206e1dc *)(c + 0x300))[c[0xd0f] * 0x24].mode = 1;
        }
        break;
    default:
        return;
    }
    if (r >= 0) {
        func_0206e614(func_0206e43c(r, o, a, c), c);
    }
}

#pragma thumb reset
