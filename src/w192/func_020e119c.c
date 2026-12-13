#include <nitro/types.h>

#pragma thumb on
int func_020e119c(double x) {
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
