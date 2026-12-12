#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 kind;
} W68Ev2;

W68Ctx *func_020b5490(void);
void func_020b5620(int s);
void func_020b6218(void);
void func_020b55c0(int err, void *p, int code, int line);
int func_020deea4(void (*cb)(void), int x);
void func_020b6808(void);

void func_020b6948(W68Ev2 *e) {
    W68Ctx *c = func_020b5490();
    switch (e->kind) {
    case 0:
        if (c->state == 12) {
            func_020b5620(0xa);
            func_020b6218();
            break;
        }
        switch (func_020deea4(func_020b6808, 0)) {
        case 2:
            break;
        case 8:
            func_020b5620(0xc);
            func_020b55c0(1, c->f12e0, 0, 0x4fa);
            break;
        case 3:
            func_020b5620(0xa);
            func_020b6218();
            break;
        default:
            func_020b5620(0xb);
            func_020b55c0(7, c->f12e0, 0, 0x506);
            break;
        }
        break;
    case 1:
    case 3:
        func_020b5620(0xa);
        func_020b6218();
        break;
    case 2:
    case 4:
    default:
        func_020b5620(0xb);
        func_020b55c0(7, c->f12e0, 0, 0x519);
        break;
    }
}

#pragma thumb reset
