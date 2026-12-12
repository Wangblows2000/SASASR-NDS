#include <nitro/types.h>
#include <w62/wm374.h>

#pragma thumb on

extern u8 data_020fddba[];
extern u8 data_020fddb4[];

void func_02089bb8(W62ScanMsg *msg) {
    s32 i;
    W62Wm374 *w;
    W62Bss *b;
    s32 j;
    W62Peer *p;

    for (i = 0; i < msg->count; i++) {
        b = msg->bss[i];
        func_020d74f4(b, 0xc0);
        if (func_020e1324(b->fc, data_020fddba, 8) != 0) {
            continue;
        }
        for (j = 0, w = data_02120374, p = w->peer; j < 0x10; j++) {
            if (func_020e1324(b->mac, p[j].mac, 6) == 0) {
                if (w->peer[j].f6 == 0 && (b->f15 & 1)) {
                    if (w->cb) {
                        w->cb(1);
                    }
                    return;
                }
                goto next;
            }
        }
        for (j = 0, p = w->peer; j < 0x10; j++) {
            if (func_020e1324(p[j].mac, data_020fddb4, 6) == 0) {
                func_020d5208(b->mac, w->peer[j].mac, 6);
                data_02120374->peer[j].f6 = (b->f15 & 1) ? 1 : 0;
                break;
            }
        }
    next:;
    }
}

#pragma thumb reset
