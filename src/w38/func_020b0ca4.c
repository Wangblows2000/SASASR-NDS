#include <nitro/types.h>

#pragma thumb on

extern char data_02112b80[];
s32 func_020d680c(char *dst, const char *fmt, ...);
BOOL func_020b0cc8(void *b, const char *s);

void func_020b0ca4(void *b, s32 v) {
    char tmp[0x14];
    func_020d680c(tmp, data_02112b80, v);
    func_020b0cc8(b, tmp);
}

#pragma thumb reset
