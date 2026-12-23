#include <nitro/types.h>
#include <w62/wm374.h>

#pragma thumb on

extern u8 kSsidPrefix_util_usb_search[];

void DWCUtilUsbSearch_WatchConnectors(W62ScanMsg *msg) {
    s32 i;
    u16 n;
    W62Wm374 *w;
    W62Bss *b;
    s32 j;

    if (sWork_util_usb_search->f1b95) {
        if (sWork_util_usb_search->cb) {
            sWork_util_usb_search->cb(sWork_util_usb_search->f1b95);
        }
        return;
    }
    DC_InvalidateRange(sWork_util_usb_search->ff00, 0x400);
    i = 0;
    n = msg->count;
    if (i < n) {
        w = sWork_util_usb_search;
        do {
            b = msg->bss[i];
            if (memcmp(b->fc, kSsidPrefix_util_usb_search, 8) != 0) {
                goto next;
            }
            if (!(b->f15 & 1)) {
                goto next;
            }
            for (j = 0; j < 0x10; j++) {
                if (memcmp(b->mac, w->peer[j].mac, 6) == 0) {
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
