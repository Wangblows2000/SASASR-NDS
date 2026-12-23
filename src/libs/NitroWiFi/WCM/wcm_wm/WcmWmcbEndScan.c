#include <nitro/types.h>

#pragma thumb on

void WcmSetPhase(int s);
void WcmWmReset(void);
void WcmNotify(int a, void *b, int c, int d);

void WcmWmcbEndScan(u16 *m) {
    switch (m[1]) {
    case 0:
        WcmSetPhase(3);
        WcmNotify(0, 0, 0, 0x3c5);
        break;
    case 1:
        WcmWmReset();
        break;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, 0, 0, 0x3d5);
        break;
    }
}

#pragma thumb reset
