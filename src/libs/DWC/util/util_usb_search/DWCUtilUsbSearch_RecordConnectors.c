#include <nitro/types.h>
#include <w62/wm374.h>

#pragma thumb on

extern u8 kSsidPrefix_util_usb_search[];
extern u8 kEmptyMac_util_usb_search[];

void DWCUtilUsbSearch_RecordConnectors(W62ScanMsg *msg) {
    s32 i;
    W62Wm374 *w;
    W62Bss *b;
    s32 j;
    W62Peer *p;

    for (i = 0; i < msg->count; i++) {
        b = msg->bss[i];
        DC_InvalidateRange(b, 0xc0);
        if (memcmp(b->fc, kSsidPrefix_util_usb_search, 8) != 0) {
            continue;
        }
        for (j = 0, w = sWork_util_usb_search, p = w->peer; j < 0x10; j++) {
            if (memcmp(b->mac, p[j].mac, 6) == 0) {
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
            if (memcmp(p[j].mac, kEmptyMac_util_usb_search, 6) == 0) {
                MI_CpuCopy8(b->mac, w->peer[j].mac, 6);
                sWork_util_usb_search->peer[j].f6 = (b->f15 & 1) ? 1 : 0;
                break;
            }
        }
    next:;
    }
}

#pragma thumb reset
