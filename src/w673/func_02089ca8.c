#include <nitro/types.h>
#include <w62/wm374.h>

#pragma thumb on

extern u8 data_020fddba[];

void func_02089ca8(W62ScanMsg *msg) {
    s32 i;
    u16 n;
    W62Wm374 *w;
    W62Bss *b;
    s32 j;

    if (data_02120374->f1b95) {
        if (data_02120374->cb) {
            data_02120374->cb(data_02120374->f1b95);
        }
        return;
    }
    func_020d74f4(data_02120374->ff00, 0x400);
    i = 0;
    n = msg->count;
    if (i < n) {
        w = data_02120374;
        do {
            b = msg->bss[i];
            if (func_020e1324(b->fc, data_020fddba, 8) != 0) {
                goto next;
            }
            if (!(b->f15 & 1)) {
                goto next;
            }
            for (j = 0; j < 0x10; j++) {
                if (func_020e1324(b->mac, w->peer[j].mac, 6) == 0) {
                    if (w->peer[j].f6 != 0) {
                        goto next;
                    }
                    if (w->cb) {
                        w->cb(1);
                    } else {
                        w->f1b95 = 1;
                    }
                    return;
                }
            }
        next:;
        } while (++i < n);
    }
}

#pragma thumb reset
