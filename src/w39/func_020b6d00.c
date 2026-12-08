#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u8 fc[0x24 - 0xc];
    u16 f24;
    u8 pad26[0x2c - 0x26];
    void (*f2c)(int res);
} UnkWork_020b6d00;

UnkWork_020b6d00 *func_020b5b84(void);
void func_020b5690(void);
void func_020b5cd8(void *q);

void func_020b6d00(u16 *r) {
    UnkWork_020b6d00 *w = func_020b5b84();
    int res;
    void (*cb)(int res);
    if (r[0] == 0x12) {
        w->f24 = r[1];
        if (r[1] == 0) {
            func_020b5690();
        }
        switch (w->f24) {
        case 0:
            res = 0;
            break;
        case 1:
        default:
            res = -5;
            break;
        }
        cb = w->f2c;
        w->f2c = 0;
        func_020b5cd8(w->fc);
        cb(res);
    }
}

#pragma thumb reset
