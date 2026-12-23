#include <nitro/types.h>

typedef struct {
    char *s;
    u32 n;
    u32 pos;
} UnkOut_020e29e8;

s32 __pformatter(void *proc, void *arg, const char *fmt, char *ap, u32 unk);
void *__StringWrite(void *arg, const char *s, u32 n);

#pragma thumb on
u32 vsnprintf(char *s, u32 n, const char *fmt, char *ap) {
    UnkOut_020e29e8 out;
    u32 ret;

    out.s = s;
    out.n = n;
    out.pos = 0;
    ret = __pformatter(__StringWrite, &out, fmt, ap, 0);
    if (s != NULL) {
        if (ret < n) {
            s[ret] = 0;
        } else if (n != 0) {
            s[n - 1] = 0;
        }
    }
    return ret;
}
#pragma thumb reset
