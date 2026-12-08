#include <nitro/types.h>

#pragma thumb on

extern char data_02113604[];
s32 func_020d680c(char *dst, const char *fmt, ...);
void func_020b2864(void *c, const char *key, const char *val);

void func_020b28a0(void *c, const char *key, s32 v) {
    char tmp[0x14];
    func_020d680c(tmp, data_02113604, v);
    func_020b2864(c, key, tmp);
}

#pragma thumb reset
