#include <nitro/types.h>

#pragma thumb on

extern char data_021081c4[];
s32 DWC_GetMatchIntValue(const char *a, const char *b, s32 n);

s32 WfcLink_EvaluateFriendMatch(const char *s)
{
    s32 r = DWC_GetMatchIntValue(s, data_021081c4, -1);
    if (r < 0) {
        return 0;
    }
    if (r != 0) {
        return 0;
    }
    return 10;
}

#pragma thumb reset
