#include <nitro/types.h>

#pragma thumb on

extern char data_02110338[];
void gpiSetErrorString(void *p, const char *msg);
char *gsirealloc(char *d, int size);
void memcpy(void *dst, const void *src, int n);

typedef struct {
    char *data;
    s32 cap;
    s32 len;
} Buf_020a5770;

int gpiAppendStringToBufferLen(void *p, Buf_020a5770 *b, const char *s, s32 n) {
    s32 len;
    s32 cap;
    char *d;
    if (s == 0)
        return 0;
    len = b->len;
    cap = b->cap;
    d = b->data;
    if (cap - len < n) {
        cap += (n < 0x800) ? 0x800 : n;
        d = gsirealloc(d, cap + 1);
        if (d == 0) {
            gpiSetErrorString(p, data_02110338);
            return 1;
        }
    }
    memcpy(d + len, s, n);
    d[(u32)(len + n)] = 0;
    b->cap = cap;
    b->len += n;
    b->data = d;
    return 0;
}

#pragma thumb reset
