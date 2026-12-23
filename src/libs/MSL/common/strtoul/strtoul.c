#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const u8 *p;
    s32 eof;
} UnkSrc_020e4670;

extern int errno;
int __StringRead(UnkSrc_020e4670 *src, int c, int action);
u32 __strtoul(int base, u32 max, int (*get)(UnkSrc_020e4670 *, int, int), UnkSrc_020e4670 *src, int *count, int *neg, int *ovf);

u32 strtoul(const char *s, char **end, int base) {
    int count;
    int neg;
    int ovf;
    UnkSrc_020e4670 src;
    u32 v;

    src.eof = 0;
    src.p = (const u8 *)s;
    v = __strtoul(base, 0x7fffffff, __StringRead, &src, &count, &neg, &ovf);
    if (end) {
        *end = (char *)s + count;
    }
    if (ovf) {
        v = (u32)-1;
        errno = 0x22;
    } else if (neg) {
        v = -v;
    }
    return v;
}

#pragma thumb reset
