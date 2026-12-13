#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 kind;
    u16 f4;
    u16 f6;
    u16 code;
    u16 fa;
    u16 fc;
    u16 count;
    u32 f10[16];
    u16 f50[16];
} UnkEv_020b6488;

W68Ctx *func_020b5490(void);
void func_020b5620(int s);
void func_020b55c0(int err, void *p, int code, int line);
void func_020b55f0(u16 a, u16 b, u32 c, u32 d, u32 e);
void func_020b6218(void);
void func_020d74f4(void *p, u32 n);
void func_020d7510(void *p, u32 n);
void func_020b57f4(u32 a, u16 id);
s32 func_020d0234(u32 x);
u32 func_020d022c(u32 x);
u16 func_020b5570(int x);
int func_020ded24(void (*cb)(void *), void *arg);
int func_020dedf8(void (*cb)(void *));
void func_020b6638(void *e);

void func_020b6488(UnkEv_020b6488 *e) {
    W68Ctx *c;
    int r = 0x14;
    int i;
    u32 n;
    u32 t;

    c = func_020b5490();
    switch (e->kind) {
    case 0:
        if (c->state == 5) {
            func_020b5620(6);
            func_020b55c0(0, NULL, 0, 0x346);
        }
        switch (c->state) {
        case 6:
            c->f12da = 7;
            if (e->code == 5) {
                func_020d74f4(c->f22a0, c->f22a4);
                for (i = 0; i < e->count; i++) {
                    func_020b57f4(e->f10[i], e->f50[i]);
                    func_020b55f0(7, 0, e->f10[i], (u32)e, 0x35c);
                }
            }
            if ((c->f12d4 & 0xc00000) == 0xc00000) {
                n = func_020d0234(c->f12d4 & 0x3ffe);
                if (n != 0) {
                    t = c->f22e4;
                    if (t % n == 0) {
                        func_020b55f0(8, 0, t, 0, 0x36a);
                    }
                }
            }
            c->f22a6 = (1 << func_020b5570((u16)(0x20 - func_020d022c(e->fa)))) >> 1;
            func_020d7510(c->f22a0, c->f22a4);
            c->f22e4++;
            r = func_020ded24((void (*)(void *))func_020b6488, &c->f22a0);
            break;
        case 7:
            r = func_020dedf8(func_020b6638);
            break;
        case 0xd:
            func_020b6218();
            return;
        }
        switch (r) {
        case 2:
            break;
        case 8:
            func_020b5620(0xc);
            func_020b55c0(1, NULL, 0, 0x395);
            return;
        case 3:
        default:
            func_020b5620(0xb);
            func_020b55c0(7, NULL, 0, 0x39e);
            return;
        }
        break;
    case 1:
        func_020b6218();
        return;
    case 2:
    case 3:
    case 4:
    default:
        func_020b5620(0xb);
        func_020b55c0(7, NULL, 0, 0x3af);
        break;
    }
}

#pragma thumb reset
