#include <nitro/types.h>

#pragma thumb on

double func_020e6868(double x, double y) {
    ((u32 *)&x)[1] = (((u32 *)&x)[1] & 0x7fffffff) | (((u32 *)&y)[1] & 0x80000000);
    return x;
}

#pragma thumb reset
