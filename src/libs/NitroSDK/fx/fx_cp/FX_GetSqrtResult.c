#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

fx32 FX_GetSqrtResult(void) {
    while (W45_SQRTCNT & W45_BUSY) {
    }
    return (fx32)((W45_SQRT_RES + 0x200) >> 10);
}

#pragma thumb reset
