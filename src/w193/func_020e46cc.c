#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const u8 *p;
    s32 eof;
} UnkSrc_020e46cc;

extern int data_0212ce24;
int func_020e3634(UnkSrc_020e46cc *src, int c, int action);
u32 func_020e4450(int base, u32 max, int (*get)(UnkSrc_020e46cc *, int, int), UnkSrc_020e46cc *src, int *count, int *neg, int *ovf);

s32 func_020e46cc(const char *s, char **end, int base) {
    int count;
    int neg;
    int ovf;
    UnkSrc_020e46cc src;
    u32 v;

    src.eof = 0;
    src.p = (const u8 *)s;
    v = func_020e4450(base, 0x7fffffff, func_020e3634, &src, &count, &neg, &ovf);
    if (end) {
        *end = (char *)s + count;
    }
    if (ovf || (!neg && v > 0x7fffffff) || (neg && v > 0x80000000)) {
        v = neg ? 0x80000000 : 0x7fffffff;
        data_0212ce24 = 0x22;
        return v;
    }
    if (neg) {
        v = -v;
    }
    return v;
}

#pragma thumb reset
