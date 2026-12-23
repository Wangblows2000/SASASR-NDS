#include <nitro/types.h>

s32 PM_SendUtilityCommand(u32 reg, u32 val, u16 *data);

#pragma thumb on
s32 PM_GetBackLight(BOOL *a, BOOL *b) {
    u16 v;
    s32 r = PM_SendUtilityCommand(0xf, 3, &v);
    if (r == 0) {
        if (a != NULL) {
            *a = (v & 8) ? TRUE : FALSE;
        }
        if (b != NULL) {
            *b = (v & 4) ? TRUE : FALSE;
        }
    }
    return r;
}
#pragma thumb reset
