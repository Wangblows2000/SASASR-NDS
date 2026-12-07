#include <nitro/types.h>
#include "w16/skipws.h"

#pragma thumb on

char *func_020568b8(void *o, char *buf, s32 len, s32 *b, s32 *a);
char *func_02056994(void *o, char *p, s32 n);

s32 func_02056840(void *o, char *buf, s32 len) {
    s32 b;
    s32 a;
    char *end;
    char *p;
    char *q;
    b = 0x1000;
    a = 1;
    end = buf + len;
    p = func_020568b8(o, buf, len, &b, &a);
    if (p == NULL) {
        return 1;
    }
    if (a != 1) {
        return 1;
    }
    q = p + 1;
    while (q != NULL) {
        q = SkipWs_w16(q, end - p);
        if (q == NULL) {
            break;
        }
        q = func_02056994(o, q, end - q);
    }
    return 0;
}

#pragma thumb reset
