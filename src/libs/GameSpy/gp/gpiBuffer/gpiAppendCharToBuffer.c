#include <nitro/types.h>

#pragma thumb on

extern char data_02110338[];
void gpiSetErrorString(void *p, const char *msg);
char *gsirealloc(char *d, int size);

typedef struct {
    char *data;
    s32 cap;
    s32 len;
} Buf_020a5728;

int gpiAppendCharToBuffer(void *p, Buf_020a5728 *b, int c) {
    s32 len = b->len;
    s32 cap = b->cap;
    char *d = b->data;
    if (cap == len) {
        cap += 0x800;
        d = gsirealloc(d, cap + 1);
        if (d == 0) {
            gpiSetErrorString(p, data_02110338);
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
