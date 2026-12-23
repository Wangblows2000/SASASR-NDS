#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u8 f4[0x24 - 4];
    u16 f24;
    u8 pad26[0x2c - 0x26];
    s32 f2c;
} UnkWork_020b6154;

UnkWork_020b6154 *WCMi_GetCpsifWork(void);
int WM_SetDCFData(void (*cb)(void *), void *a, void *b, int c);
void WcmCpsifWmCallback(void *arg);
void WcmCpsifWmAsyncCallback(void *arg);
void OS_SleepThread(void *q);

int WcmWmSendDCFData(void *a, void *b, int c, int d) {
    UnkWork_020b6154 *w = WCMi_GetCpsifWork();
    void (*cb)(void *);
    if (d == 0) {
        cb = WcmCpsifWmCallback;
    } else {
        cb = WcmCpsifWmAsyncCallback;
        w->f2c = d;
    }
    switch (WM_SetDCFData(cb, a, b, c)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        return -5;
    case 2:
        break;
    }
    if (d == 0) {
        OS_SleepThread(w->f4);
        switch (w->f24) {
        case 0:
            break;
        case 1:
        default:
            return -5;
        }
    }
    return c;
}

#pragma thumb reset
