#include <nitro/types.h>
#include "w45/hw.h"

#pragma thumb on

fx32 FX_GetDivResult(void) {
    while (W45_DIVCNT & W45_BUSY) {
    }
    return (fx32)((W45_DIV_RES64 + 0x80000) >> 20);
}

#pragma thumb reset
