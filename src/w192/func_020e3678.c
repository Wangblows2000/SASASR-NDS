#include <nitro/types.h>

typedef struct {
    const u8 *p;
    s32 eof;
} UnkSrc_020e3678;

int func_020e3634(UnkSrc_020e3678 *src, int c, int action);
s32 func_020e2e74(void *proc, void *arg, const char *fmt, char *ap, u32 unk);

#pragma thumb on
s32 func_020e3678(const u8 *s, const char *fmt, char *ap) {
    UnkSrc_020e3678 src;

    src.p = s;
    if (s == NULL || *s == 0) {
        return -1;
    }
    src.eof = 0;
    return func_020e2e74(func_020e3634, &src, fmt, ap, 0);
}
#pragma thumb reset
