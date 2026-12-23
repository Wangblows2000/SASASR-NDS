#include <nitro/types.h>
#include "libs/DWC/util/util_usb_search.h"
#include "libs/DWC/util/util_task.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct W62Peer W62Peer;
typedef struct W62Wm374_DWCUtilUsbSearch_RecordConnectors W62Wm374_DWCUtilUsbSearch_RecordConnectors;
typedef struct W62Wm374_DWCUtilUsbSearch_WatchConnectors W62Wm374_DWCUtilUsbSearch_WatchConnectors;

struct W62Peer {
    u8 mac[6];
    u8 f6;
};

struct W62Wm374_DWCUtilUsbSearch_RecordConnectors {
    u8 pad0[0xf00];
    u8 ff00[0x400];          /* 0xf00 */
    W62Peer peer[0x10];      /* 0x1300 */
    void (*cb)(s32 a);       /* 0x1370 */
    u8 pad1374[0x1b88 - 0x1374];
    u64 f1b88;               /* 0x1b88 */
    u32 f1b90;
    u8 f1b94;
    u8 f1b95;
    u8 f1b96;
};

struct W62Wm374_DWCUtilUsbSearch_WatchConnectors {
    u8 pad0[0xf00];
    u8 ff00[0x400];          /* 0xf00 */
    DWCUtilUsbConnector peer[0x10];      /* 0x1300 */
    void (*cb)(s32 a);       /* 0x1370 */
    u8 pad1374[0x1b88 - 0x1374];
    u64 f1b88;               /* 0x1b88 */
    u32 f1b90;
    u8 f1b94;
    u8 f1b95;
    u8 f1b96;
};

#pragma thumb on

void DWCUtilUsbSearch_SetCallback(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_usb_search) + 0x1370) = p0;
}

void DWCUtilUsbSearch_WmCallback(u16 *msg) {
    if (msg[1] == 0) {
        if (sWork_util_usb_search->f1b94 != 0) {
            if (msg[0] == 2) {
                sWork_util_usb_search->f1b94 = 2;
            }
        } else if (msg[0] == 0x26) {
            switch (msg[4]) {
            case 5:
                if (sWork_util_usb_search->f1b96 != 0) {
                    DWCUtilUsbSearch_WatchConnectors((W62ScanMsg *)msg);
                } else {
                    DWCUtilUsbSearch_RecordConnectors((W62ScanMsg *)msg);
                }
                DWCUtilUsbSearch_StartScan();
                break;
            case 4:
                DWCUtilUsbSearch_StartScan();
                break;
            default:
                ((void (*)(u16 *))OS_Terminate)(msg);
                break;
            }
        }
    }
}

#pragma thumb reset

/* view of *sWork_util_usb_search (see include/w29/wm374.h) */

#pragma thumb on

void DWCUtilUsbSearch_RecordConnectors(W62ScanMsg *msg) {
    s32 i;
    W62Wm374_DWCUtilUsbSearch_RecordConnectors *w;
    W62Bss *b;
    s32 j;
    W62Peer *p;

    for (i = 0; i < msg->count; i++) {
        b = msg->bss[i];
        DC_InvalidateRange(b, 0xc0);
        if (memcmp(b->fc, kSsidPrefix_util_usb_search, 8) != 0) {
            continue;
        }
        for (j = 0, w = (*(W62Wm374_DWCUtilUsbSearch_RecordConnectors * *)&sWork_util_usb_search), p = w->peer; j < 0x10; j++) {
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
                (*(W62Wm374_DWCUtilUsbSearch_RecordConnectors * *)&sWork_util_usb_search)->peer[j].f6 = (b->f15 & 1) ? 1 : 0;
                break;
            }
        }
    next:;
    }
}

#pragma thumb reset

/* view of *sWork_util_usb_search (see include/w29/wm374.h) */

#pragma thumb on

void DWCUtilUsbSearch_WatchConnectors(W62ScanMsg *msg) {
    s32 i;
    u16 n;
    W62Wm374_DWCUtilUsbSearch_WatchConnectors *w;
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
        w = (W62Wm374_DWCUtilUsbSearch_WatchConnectors *)sWork_util_usb_search;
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
                    if (w->peer[j].isAccepting != 0) {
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

/* view of *sWork_util_usb_search (see include/w29/wm374.h) */

#pragma thumb on

void DWCUtilUsbSearch_DecideTask(void *task) {
    u64 t;
    W62Wm374_DWCUtilUsbSearch_DecideTask *w;
    u8 b;
    u8 a;
    s32 j;
    DWCUtilUsbConnector *p;

    t = OS_GetTick();
    w = sWork_util_usb_search;
    if (t < w->f1b88 + 0x17f898) {
        return;
    }
    a = 0;
    b = 0;
    for (j = 0, p = w->peer; j < 0x10; j++) {
        if (memcmp(p[j].mac, kEmptyMac_util_usb_search, 6) != 0) {
            if (w->peer[j].isAccepting) {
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
    DWCUtilTask_DeleteLater(0, (s32)task);
}

#pragma thumb reset

