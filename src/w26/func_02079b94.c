// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

void *func_02079880(void *ctx, int *tag, u32 *len);
void func_0207a76c(void *dst, void *src, u32 len, void *key, int n);
void func_020e1294(void *dst, const void *src, u32 n);

u32 func_02079b94(void *ctx, int want, void *dst, void *key) {
    int tag;
    u32 len;
    void *src = func_02079880(ctx, &tag, &len);
    if (src == NULL) {
        return 0;
    }
    if (tag != want) {
        return 0;
    }
    if (key != NULL) {
        func_0207a76c(dst, src, len, key, 0x10);
        len -= 8;
    } else {
        func_020e1294(dst, src, len);
    }
    return len;
}

#pragma thumb reset
