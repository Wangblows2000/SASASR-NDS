#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *data;
    s32 cap;
    s32 len;
    s32 pos;
} Buf_020a5b34;

int func_020a5820(void *p, void *a1, char *src, s32 n, s32 *a, s32 *used, void *x);
void func_020e12ac(void *dst, const void *src, s32 n);

int func_020a5b34(void *p, void *a1, Buf_020a5b34 *b, s32 *out, BOOL shift, void *x) {
    char *d = b->data;
    s32 len = b->len;
    s32 pos = b->pos;
    s32 done;
    s32 rem;
    s32 a;
    s32 used;
    int r;
    rem = len - pos;
    done = 0;
    if (rem == 0)
        return done;
    do {
        r = func_020a5820(p, a1, d + (pos + done), rem, &a, &used, x);
        if (r != 0)
            return r;
        if (used != 0) {
            done += used;
            rem -= used;
        }
    } while (used != 0 && rem != 0);
    if (shift) {
        if (done > 0) {
            func_020e12ac(d, d + done, rem + 1);
            len -= done;
        }
    } else {
        pos += done;
    }
    b->pos = pos;
    b->len = len;
    if (out != 0)
        *out = a;
    return 0;
}

#pragma thumb reset
