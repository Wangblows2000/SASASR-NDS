/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCM_GetApMacAddress();

s32 SOCL_LinkIsOn(void) {
    s32 t0 = WCM_GetApMacAddress();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
