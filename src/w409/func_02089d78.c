#include <nitro/types.h>
#include <w62/wm374.h>

#pragma thumb on

extern u8 data_020fddb4[];

u64 func_020d7dd8(void);
void func_0208e3c8(s32 a, void *task);

void func_02089d78(void *task) {
    u64 t;
    W62Wm374 *w;
    u8 b;
    u8 a;
    s32 j;
    W62Peer *p;

    t = func_020d7dd8();
    w = data_02120374;
    if (t < w->f1b88 + 0x17f898) {
        return;
    }
    a = 0;
    b = 0;
    for (j = 0, p = w->peer; j < 0x10; j++) {
        if (func_020e1324(p[j].mac, data_020fddb4, 6) != 0) {
            if (w->peer[j].f6) {
                b = 1;
            } else {
                a = 1;
            }
        }
    }
    if (b && a) {
        if (w->cb) {
            w->cb(2);
        }
    } else if (b) {
        if (w->cb) {
            w->cb(1);
        }
    } else if (!a) {
        if (w->cb) {
            w->cb(0);
        }
    }
    data_02120374->f1b90 = 0;
    data_02120374->f1b96 = 1;
    func_0208e3c8(0, task);
}

#pragma thumb reset
