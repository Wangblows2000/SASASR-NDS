#include <nitro/types.h>

#pragma thumb on

double fabs(double x) {
    ((u32 *)&x)[1] &= 0x7fffffff;
    return x;
}

#pragma thumb reset
