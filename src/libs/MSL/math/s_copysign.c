#include <nitro/types.h>
#include "libs/MSL/math/s_copysign.h"

#pragma thumb on

double copysign(double x, double y) {
    ((u32 *)&x)[1] = (((u32 *)&x)[1] & 0x7fffffff) | (((u32 *)&y)[1] & 0x80000000);
    return x;
}

#pragma thumb reset
