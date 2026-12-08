#include <nitro/types.h>

#pragma thumb on

extern char *data_021115a0;
extern char data_021115c8[];

char *func_020ac458(char *s, s32 len);
void func_020ac384(char *buf, s32 len);
void func_020ac6e8(char *s, s32 len);

s32 func_020ac77c(char *p, s32 len) {
    char *q;
    s32 total = len;
    q = func_020ac458(p, len);
    while (len > 0 && q != 0) {
        s32 n;
        data_021115a0 = data_021115c8;
        n = q - p;
        func_020ac384(p, n);
        func_020ac6e8(p, n);
        len -= n + 7;
        p = q + 7;
        if (len > 0) {
            q = func_020ac458(p, len);
        }
    }
    return total - len;
}

#pragma thumb reset
