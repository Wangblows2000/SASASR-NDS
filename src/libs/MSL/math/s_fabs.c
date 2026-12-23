#include <nitro/types.h>
#include "libs/MSL/math/s_fabs.h"

#pragma thumb on

double fabs(double x) {
    ((u32 *)&x)[1] &= 0x7fffffff;
    return x;
}

#pragma thumb reset
