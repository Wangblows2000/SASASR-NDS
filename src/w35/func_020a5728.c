#include <nitro/types.h>

#pragma thumb on

extern char data_02110338[];
void func_020abe88(void *p, const char *msg);
char *func_0209c68c(char *d, int size);

typedef struct {
    char *data;
    s32 cap;
    s32 len;
} Buf_020a5728;

int func_020a5728(void *p, Buf_020a5728 *b, int c) {
    s32 len = b->len;
    s32 cap = b->cap;
    char *d = b->data;
    if (cap == len) {
        cap += 0x800;
        d = func_0209c68c(d, cap + 1);
        if (d == 0) {
            func_020abe88(p, data_02110338);
            return 1;
        }
    }
    d[len] = c;
    d[(u32)(len + 1)] = 0;
    b->len++;
    b->data = d;
    b->cap = cap;
    return 0;
}

#pragma thumb reset
