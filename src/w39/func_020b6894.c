#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad8[0xe - 8];
    u16 fe;
    u8 pad10[0x18 - 0x10];
    u8 f18[6];
    u8 f1e[0x2c - 0x1e];
    u8 f2c[4];
} UnkBody_020b6894;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    UnkBody_020b6894 *f8;
} UnkMsg_020b6894;

W39Ctx *func_020b5490(void);
void func_020b5620(int s);
void func_020b6218(void);
void func_020b55c0(int a, void *b, int c, int d);
void func_020b5e04(s32 x);
void func_020d74f4(void *p, u32 n);
void func_020b5b70(void *a, void *b, void *c, u16 d);

void func_020b6894(UnkMsg_020b6894 *m) {
    W39Ctx *ctx = func_020b5490();
    switch (m->f2) {
    case 0:
        switch (m->f4) {
        case 0xe:
            if (ctx->state == 12) {
                func_020b5620(8);
                func_020b6218();
                return;
            }
            func_020b5620(9);
            func_020b55c0(0, ctx->f12e0, 0, 0x4b7);
            break;
        case 0xf:
            func_020b5e04((u8)(m->f8->fe >> 8));
            func_020d74f4(m->f8, 0x620);
            func_020b5b70(m->f8->f1e, m->f8->f18, m->f8->f2c, m->f8->f6);
            break;
        default:
            func_020b5620(11);
            func_020b55c0(7, ctx->f12e0, m->f4, 0x4c6);
            break;
        }
        break;
    case 4:
    default:
        func_020b5620(11);
        func_020b55c0(7, ctx->f12e0, 0, 0x4d1);
        break;
    }
}

#pragma thumb reset
