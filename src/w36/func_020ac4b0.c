#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

s32 func_020ac4b0(s32 a, s32 b, s32 c) {
    s32 i;
    W36GsEnt *e;
    if (data_02121050.list == 0) {
        return -1;
    }
    for (i = 0; i < func_0209ae5c(data_02121050.list); i++) {
        e = func_0209ae60(data_02121050.list, i);
        if (e->a == a && e->b == b && e->c == c) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
