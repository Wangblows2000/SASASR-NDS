#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

BOOL func_020d7188(void *q, void *msg, u32 flags);
void func_020c6644(u32 mask);
void func_020c6628(u32 mask);
void func_020c6680(int alarm);
void func_020d9230(u32 a, u32 b, u32 c, u32 d);

void func_020c7108(void) {
    W44SndOut *d = &data_02126da0;
    if (d->active) {
        BOOL hasAlarm = d->alarm >= 0 ? TRUE : FALSE;
        func_020d90d8(d->chMask, d->capMask, hasAlarm ? 1 << d->alarm : 0, 0);
        if (hasAlarm) {
            u32 old = func_020d95f0();
            func_020d94a4(1);
            func_020d95ac(old);
            while (func_020d7188(data_02126d60, NULL, 0)) {
            }
        }
        if (d->capMask) {
            func_020c6644(d->capMask);
        }
        if (d->alarmBit) {
            func_020c6628(d->alarmBit);
        }
        if (hasAlarm) {
            func_020c6680(d->alarm);
        }
        if (d->mode == 1) {
            func_020d9230(0, 0, 0, 0);
        }
        d->active = 0;
    }
}

#pragma thumb reset
