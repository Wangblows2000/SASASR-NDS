#include <nitro/types.h>

#pragma thumb on

extern char data_021081c4[];
extern char data_021081ec[];
s32 DWC_GetMatchIntValue(const char *a, const char *b, s32 n);

s32 WfcLink_EvaluateAnybodyMatch(const char *s)
{
    s32 r;
    if (DWC_GetMatchIntValue(s, data_021081ec, -1) < 0) {
        return 0;
    }
    r = DWC_GetMatchIntValue(s, data_021081c4, -1);
    if (r < 0) {
        return 0;
    }
    if (r != 0) {
        return 0;
    }
    return 1000;
}

#pragma thumb reset
