#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 code;
    u16 kind;
} UnkEv_020b62a8;

W68Ctx *func_020b5490(void);
void func_020b5620(int s);
void func_020b55c0(int err, void *p, int code, int line);
int func_020deb04(void (*cb)(void *));
int func_020de0cc(void);
int func_020deadc(void (*cb)(void *));
int func_020dfd30(void (*cb)(void *), int a);
int func_020dfc74(void (*cb)(void *), int type, int len, void *key);
int func_020dee20(void (*cb)(void *), void *buf, int a, int b, u16 c);
void func_020b668c(void *e);

#define ERRP(c) (*(s16 *)&(c)->f12da == 5 ? (void *)(c)->f12e0 : NULL)

void func_020b62a8(UnkEv_020b62a8 *e) {
    W68Ctx *c;
    int r = 0x14;
    u32 v;

    c = func_020b5490();
    switch (e->kind) {
    case 0:
        switch (e->code) {
        case 3:
            r = func_020deb04((void (*)(void *))func_020b62a8);
            break;
        case 4:
            switch (func_020de0cc()) {
            case 0:
                func_020b5620(1);
                func_020b55c0(0, NULL, 0, 0x2a4);
                return;
            case 4:
            default:
                func_020b5620(0xb);
                func_020b55c0(7, NULL, 0, 0x2ad);
                return;
            }
        case 5:
            func_020b5620(3);
            func_020b55c0(0, NULL, 0, 0x2b4);
            return;
        case 6:
            r = func_020deadc((void (*)(void *))func_020b62a8);
            break;
        case 0x1d:
            r = func_020dfd30((void (*)(void *))func_020b62a8, 0);
            break;
        case 0x19:
            r = func_020dfc74((void (*)(void *))func_020b62a8, c->keytype, c->keylen, c->key);
            break;
        case 0x27:
            v = c->f12d4;
            r = func_020dee20(func_020b668c, c->f12e0, 0, (v & 0x30000) == 0x30000 ? 0 : 1, (v & 0xc0000) == 0xc0000 ? 1 : 0);
            break;
        }
        switch (r) {
        case 2:
            break;
        case 8:
            func_020b5620(0xc);
            func_020b55c0(1, ERRP(c), 0, 0x2f0);
            return;
        case 3:
        default:
            func_020b5620(0xb);
            func_020b55c0(7, ERRP(c), 0, 0x2f9);
            return;
        }
        break;
    case 1:
        func_020b5620(0xc);
        func_020b55c0(1, ERRP(c), 0, 0x31f);
        return;
    case 2:
    case 3:
    case 4:
    default:
        func_020b5620(0xb);
        func_020b55c0(7, ERRP(c), 0, 0x329);
        break;
    }
}

#pragma thumb reset
