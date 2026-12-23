#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const u8 *p;
    s32 eof;
} UnkSrc_020e43f0;

extern int errno;
int __StringRead(UnkSrc_020e43f0 *src, int c, int action);
double __strtold(u32 max, int (*get)(UnkSrc_020e43f0 *, int, int), UnkSrc_020e43f0 *src, int *count, int *ovf);
double fabs(double x);

double strtod(const char *s, char **end) {
    int count;
    int ovf;
    UnkSrc_020e43f0 src;
    double v;

    src.eof = 0;
    src.p = (const u8 *)s;
    v = __strtold(0x7fffffff, __StringRead, &src, &count, &ovf);
    if (end) {
        *end = (char *)s + count;
    }
    fabs(v);
    if (ovf) {
        errno = 0x22;
    }
    return v;
}

#pragma thumb reset
