#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const u8 *p;
    s32 eof;
} UnkSrc_020e43f0;

extern int data_0212ce24;
int func_020e3634(UnkSrc_020e43f0 *src, int c, int action);
double func_020e3a6c(u32 max, int (*get)(UnkSrc_020e43f0 *, int, int), UnkSrc_020e43f0 *src, int *count, int *ovf);
double func_020e6888(double x);

double func_020e43f0(const char *s, char **end) {
    int count;
    int ovf;
    UnkSrc_020e43f0 src;
    double v;

    src.eof = 0;
    src.p = (const u8 *)s;
    v = func_020e3a6c(0x7fffffff, func_020e3634, &src, &count, &ovf);
    if (end) {
        *end = (char *)s + count;
    }
    func_020e6888(v);
    if (ovf) {
        data_0212ce24 = 0x22;
    }
    return v;
}

#pragma thumb reset
