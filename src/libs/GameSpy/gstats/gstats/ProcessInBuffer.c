#include <nitro/types.h>

#pragma thumb on

extern char *sXcodeKey_gstats;
extern char sGameSpy3DKey_gstats[];

char *FindFinal(char *s, s32 len);
void xcode_buf(char *buf, s32 len);
void ProcessStatement(char *s, s32 len);

s32 ProcessInBuffer(char *p, s32 len) {
    char *q;
    s32 total = len;
    q = FindFinal(p, len);
    while (len > 0 && q != 0) {
        s32 n;
        sXcodeKey_gstats = sGameSpy3DKey_gstats;
        n = q - p;
        xcode_buf(p, n);
        ProcessStatement(p, n);
        len -= n + 7;
        p = q + 7;
        if (len > 0) {
            q = FindFinal(p, len);
        }
    }
    return total - len;
}

#pragma thumb reset
