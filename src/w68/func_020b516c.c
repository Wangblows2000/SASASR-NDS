#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

W68Ctx *func_020b5490(void);
void func_020d5174(void *p, int v, int n);
void func_020d5208(const void *src, void *dst, int n);
void func_020b53d8(void *cb);
int func_020b6008(void);

int func_020b516c(u16 *cfg, W68Key *key, void *cb) {
    int en = func_020d83fc();
    W68Ctx *c = func_020b5490();
    int r;
    if (c == 0) {
        func_020d8410(en);
        return 1;
    }
    switch (c->state) {
    case 3:
        if (cfg == 0) {
            func_020d8410(en);
            return 1;
        }
        if (cfg[0x3c / 2] != 0) {
            func_020d8410(en);
            return 1;
        }
        if (key != 0) {
            if ((key->type <= 3 && key->len >= 4) || c->keylen > 0x40) {
                func_020d8410(en);
                return 1;
            }
            c->keytype = key->type;
            if (key->type == 0) {
                func_020d5174(c->key, 0, 0x50);
            } else if (key->type <= 3) {
                c->keylen = key->len;
                func_020d5208(key->data, c->key, 0x50);
            } else {
                c->keylen = key->len;
                func_020d5208(key->data, c->key, c->keylen);
            }
        } else {
            func_020d5174(c->key, 0, 0x54);
        }
        func_020d5208(cfg, c->f12e0, 0xc0);
        func_020b53d8(cb);
        break;
    case 8:
        func_020d8410(en);
        return 2;
    case 9:
        func_020d8410(en);
        return 0;
    default:
        func_020d8410(en);
        return 1;
    }
    if (c->f12df == 1) {
        r = func_020b6008();
    } else {
        r = 7;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
