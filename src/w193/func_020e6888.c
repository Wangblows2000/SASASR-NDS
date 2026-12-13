#include <nitro/types.h>

#pragma thumb on

double func_020e6888(double x) {
    ((u32 *)&x)[1] &= 0x7fffffff;
    return x;
}

#pragma thumb reset
