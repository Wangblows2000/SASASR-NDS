#include <nitro/types.h>
#include "engine/Math/Math.h"
#include "libs/NitroSDK/fx/fx_cp.h"

fx32 Plane_GetDistance(fx32 *a, fx32 *b) {
    return (fx32)(a[3] + (((s64)a[0] * b[0] + (s64)a[1] * b[1] + (s64)a[2] * b[2]) >> 12));
}
