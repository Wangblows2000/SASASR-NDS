#include <nitro/types.h>

#pragma thumb on

s32 WCM_EndSearchAsync(void);
s32 WCM_BeginSearchAsync(s32 p0, s32 p1, s32 p2);

s32 WCM_SearchAsync(s32 p0, s32 p1, s32 p2) {
    if (p0 == 0 || p1 == 0) {
        return WCM_EndSearchAsync();
    }
    return WCM_BeginSearchAsync(p0, p1, p2);
}

#pragma thumb reset
