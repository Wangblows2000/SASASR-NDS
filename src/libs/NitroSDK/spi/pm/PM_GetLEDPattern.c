#include <nitro/types.h>

s32 PM_SendUtilityCommand(s32 a, s32 b, void *out);

#pragma thumb on
s32 PM_GetLEDPattern(u32 *out)
{
    u16 v;
    s32 r = PM_SendUtilityCommand(0xf, 8, &v);
    if (r == 0 && out != NULL) {
        *out = v;
    }
    return r;
}
#pragma thumb reset
