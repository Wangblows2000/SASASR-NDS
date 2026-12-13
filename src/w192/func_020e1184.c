#include <nitro/types.h>

#pragma thumb on
int func_020e1184(double x) {
    if (((u32 *)&x)[1] & 0x80000000) {
        return 1;
    }
    return 0;
}
#pragma thumb reset
