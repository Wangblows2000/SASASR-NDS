// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include "engine/Math/Math.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

static inline fx32 FX_MulInline(fx32 a, fx32 b) { return (fx32)(((s64)a * b + 0x800LL) >> 12); }
void Plane_Normalize(fx32 *q) {
    fx32 r;
    int i;
    r = FX_InvSqrt(FX_MulInline(q[0], q[0]) + FX_MulInline(q[1], q[1]) + FX_MulInline(q[2], q[2]));
    for (i = 3; i >= 0; i--) {
        q[i] = FX_MulInline(q[i], r);
    }
}
