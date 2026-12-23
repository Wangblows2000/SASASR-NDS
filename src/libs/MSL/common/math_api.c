#include <nitro/types.h>
#include "libs/MSL/common/math_api.h"

#pragma thumb on
u8 __msl_generic_count_bits64(u64 x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
    x = x + (x >> 8);
    x = x + (x >> 16);
    x = x + (x >> 32);
    return (u8)x;
}

int __signbitd(double x) {
    if (((u32 *)&x)[1] & 0x80000000) {
        return 1;
    }
    return 0;
}

int __fpclassifyd(double x) {
    u32 hi = ((u32 *)&x)[1];

    switch (hi & 0x7ff00000) {
    case 0x7ff00000:
        if ((hi & 0x000fffff) || ((u32 *)&x)[0]) {
            return 1;
        }
        return 2;
    case 0:
        if ((hi & 0x000fffff) || ((u32 *)&x)[0]) {
            return 5;
        }
        return 3;
    }
    return 4;
}
#pragma thumb reset

