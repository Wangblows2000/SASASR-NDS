#include <nitro/types.h>

typedef struct {
    const u8 *p;
    s32 eof;
} UnkSrc_020e3678;

int __StringRead(UnkSrc_020e3678 *src, int c, int action);
s32 __sformatter(void *proc, void *arg, const char *fmt, char *ap, u32 unk);

#pragma thumb on
s32 vsscanf(const u8 *s, const char *fmt, char *ap) {
    UnkSrc_020e3678 src;

    src.p = s;
    if (s == NULL || *s == 0) {
        return -1;
    }
    src.eof = 0;
    return __sformatter(__StringRead, &src, fmt, ap, 0);
}
#pragma thumb reset
