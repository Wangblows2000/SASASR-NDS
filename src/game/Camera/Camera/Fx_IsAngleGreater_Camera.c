#include <nitro/types.h>

#pragma thumb on
BOOL Fx_IsAngleGreater_Camera(const s32 *a, const s32 *b)
{
    return *a > *b;
}
#pragma thumb reset
