#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

void FX_Init(void) {
}

#pragma thumb reset

fx32 FX_Mul(fx32 a, fx32 b) {
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

fx32 FX_Mul32x64c(fx32 a, s64 b) {
    return (fx32)((b * a + 0x80000000LL) >> 32);
}

