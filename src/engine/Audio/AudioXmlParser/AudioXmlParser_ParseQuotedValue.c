#include <nitro/types.h>
#include "w16/skipws.h"

#pragma thumb on

char *AudioUtil_MemChr(const char *s, s32 c, u32 n);

char *AudioXmlParser_ParseQuotedValue(void *self, char *start, char *end, s32 *outLen) {
    char *p;
    char *q;
    char *s;
    s32 len;
    if (start == NULL || end == NULL) {
        *outLen = 0;
        return NULL;
    }
    len = end - start;
    p = SkipWs_w16(start, len);
    if (p == NULL) {
        *outLen = 0;
        return NULL;
    }
    if (*p != '"' && *p != '\'') {
        *outLen = 0;
        return NULL;
    }
    s = p + 1;
    q = AudioUtil_MemChr(s, *p, end - s);
    if (q == NULL) {
        *outLen = 0;
        return NULL;
    }
    *outLen = q - s;
    return s;
}

#pragma thumb reset
