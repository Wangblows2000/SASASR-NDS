#include <nitro/types.h>

#pragma thumb on

extern char data_021136a4[];

u32 func_020e378c(const char *s);
void func_020e1294(void *d, const void *s, u32 n);

void func_020b3ac4(char **dst, const char *s, u32 *cnt) {
    u32 n;
    if (s == 0) {
        s = data_021136a4;
    }
    n = func_020e378c(s) + 1;
    func_020e1294(*dst, s, n);
    *cnt += n;
    *dst += n;
}

#pragma thumb reset
