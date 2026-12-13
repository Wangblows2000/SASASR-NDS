#include <nitro/types.h>
#include "w187/sndalarm.h"

#pragma thumb on
u8 func_020d97ac(s32 idx, u32 a, u32 b) {
    W187SndAlarm *p = &data_0212b640[idx];
    p->a = a;
    p->b = b;
    p->cnt++;
    return *(volatile u8 *)&p->cnt;
}
#pragma thumb reset
