#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

void FX_InvAsync(fx32 x);

s64 FX_InvFx64c(fx32 x) {
    FX_InvAsync(x);
    while (W45_DIVCNT & W45_BUSY) {
    }
    return W45_DIV_RES64;
}

#pragma thumb reset
