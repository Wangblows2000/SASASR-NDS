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
    u16 fe;
} W68Ev;

W68Ctx *func_020b5490(void);
void func_020b5620(int s);
void func_020b6218(void);
void func_020b55c0(int err, void *p, int code, int line);
int func_020df2b4(void (*cb)(void), void *buf, u32 len);
void func_020b6894(void);

void func_020b668c(W68Ev *e) {
    W68Ctx *c = func_020b5490();
    switch (e->kind) {
    case 0:
        switch (e->code) {
        case 8:
        case 9:
            switch (c->state) {
            case 10:
                c->f22e8 = 0;
            case 8:
                func_020b5620(0xc);
                break;
            case 9:
                c->f22e8 = 0;
                c->f12da = 6;
            case 12:
                func_020b6218();
                break;
            case 11:
                break;
            }
            break;
        case 7:
            if (c->state == 12) {
                func_020b5620(8);
                func_020b6218();
                break;
            }
            if (e->fa >= 1 && e->fa <= 0x7d7) {
                c->f22e8 = e->fa;
                switch (func_020df2b4(func_020b6894, c->f600, 0x620)) {
                case 2:
                    break;
                case 8:
                    func_020b5620(0xc);
                    func_020b55c0(1, c->f12e0, 0, 0x430);
                    break;
                case 3:
                default:
                    func_020b5620(0xb);
                    func_020b55c0(7, c->f12e0, 0, 0x439);
                    break;
                }
            } else {
                func_020b6218();
            }
            break;
        case 6:
        case 0x1a:
            break;
        case 0:
        default:
            func_020b5620(0xb);
            func_020b55c0(7, c->f12e0, e->code, 0x447);
            break;
        }
        break;
    case 1:
        c->f22ea = e->fe;
    case 6:
    case 11:
    case 12:
        func_020b5620(8);
        func_020b6218();
        break;
    case 2:
    case 3:
    default:
        func_020b5620(0xb);
        func_020b55c0(7, c->f12e0, 0, 0x45e);
        break;
    }
}

#pragma thumb reset
