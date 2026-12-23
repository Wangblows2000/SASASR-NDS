#include <nitro/types.h>
#include <w62/wm374.h>

#pragma thumb on

extern u8 kEmptyMac_util_usb_search[];

u64 OS_GetTick(void);
void DWCUtilTask_DeleteLater(s32 a, void *task);

void DWCUtilUsbSearch_DecideTask(void *task) {
    u64 t;
    W62Wm374 *w;
    u8 b;
    u8 a;
    s32 j;
    W62Peer *p;

    t = OS_GetTick();
    w = sWork_util_usb_search;
    if (t < w->f1b88 + 0x17f898) {
        return;
    }
    a = 0;
    b = 0;
    for (j = 0, p = w->peer; j < 0x10; j++) {
        if (memcmp(p[j].mac, kEmptyMac_util_usb_search, 6) != 0) {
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
    sWork_util_usb_search->f1b90 = 0;
    sWork_util_usb_search->f1b96 = 1;
    DWCUtilTask_DeleteLater(0, task);
}

#pragma thumb reset
