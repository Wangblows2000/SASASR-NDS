#include <nitro/types.h>

#pragma thumb on

extern char data_02110338[];
void func_020abe88(void *p, const char *msg);
char *func_0209c68c(char *d, int size);
void func_020e1294(void *dst, const void *src, int n);

typedef struct {
    char *data;
    s32 cap;
    s32 len;
} Buf_020a5770;

int func_020a5770(void *p, Buf_020a5770 *b, const char *s, s32 n) {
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
        d = func_0209c68c(d, cap + 1);
        if (d == 0) {
            func_020abe88(p, data_02110338);
            return 1;
        }
    }
    func_020e1294(d + len, s, n);
    d[(u32)(len + n)] = 0;
    b->cap = cap;
    b->len += n;
    b->data = d;
    return 0;
}

#pragma thumb reset
