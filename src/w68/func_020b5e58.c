#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct { u32 a, b; } W68Tick;

W68Ctx *func_020b5490(void);
int func_020ddf50(void *p, u16 v);
void func_020b5620(int s);
BOOL func_020de624(void (*cb)(void));
void func_020d8564(W68Tick *t);
void func_020b5cf8(W68Tick *t);
int func_020dea90(void (*cb)(void));
void func_020b6254(void);
void func_020b62a8(void);

int func_020b5e58(void) {
    W68Tick t;
    W68Ctx *c = func_020b5490();
    switch (func_020ddf50(c->f13a0, c->f12c0)) {
    case 3:
        func_020b5620(0xb);
        return 7;
    case 4:
        return 5;
    case 1:
    case 2:
    case 5:
    case 6:
    default:
        func_020b5620(0xb);
        return 7;
    case 0:
        break;
    }
    if (func_020de624(func_020b6254)) {
        func_020b5620(0xb);
        return 7;
    }
    func_020d8564(&t);
    func_020b5cf8(&t);
    switch (func_020dea90(func_020b62a8)) {
    case 2:
        func_020b5620(2);
        c->f12da = 1;
        break;
    case 8:
        func_020b5620(0xc);
        return 1;
    case 3:
    default:
        func_020b5620(0xb);
        return 7;
    }
    return 3;
}

#pragma thumb reset
