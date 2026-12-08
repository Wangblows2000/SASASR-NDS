#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char data[0x578];
    s32 len;
} UnkStruct_020b0cc8;

s32 func_020e378c(const char *s);
void func_020e1294(void *dst, const void *src, s32 n);

BOOL func_020b0cc8(UnkStruct_020b0cc8 *b, const char *s) {
    s32 n = func_020e378c(s) + 1;
    s32 rem = 0x578 - b->len;
    if (n > rem) {
        n = rem;
    }
    if (n <= 0) {
        return FALSE;
    }
    func_020e1294(b->data + b->len, s, n);
    b->len += n;
    b->data[(u32)(b->len - 1)] = 0;
    return TRUE;
}

#pragma thumb reset
