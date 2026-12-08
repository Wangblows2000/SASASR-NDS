#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

extern u32 data_02126c88;
extern u8 data_02126c8c[];

void func_020c01fc(void *list, u32 ofs);
void func_020c7034(void *arg);
void func_020c7064(void *arg);

void func_020c6cbc(W44Strm *s) {
    if (data_02126c88 == 0) {
        func_020c01fc(data_02126c8c, 0);
        data_02126c88 = 1;
    }
    s->func0 = func_020c7034;
    s->arg0 = s;
    s->func1 = func_020c7064;
    s->chMask = 0;
    s->numCh = 0;
    s->arg1 = s;
    s->flags.active = 0;
    s->flags.started = 0;
}

#pragma thumb reset
