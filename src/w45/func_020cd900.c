#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

void func_020cd9cc(fx32 x);

s64 func_020cd900(fx32 x) {
    func_020cd9cc(x);
    while (W45_DIVCNT & W45_BUSY) {
    }
    return W45_DIV_RES64;
}

#pragma thumb reset
