#include <nitro/types.h>
u8 *func_0206c9f8(u32 n);
void func_020e1294(void *dst, const void *src, u32 n);
#pragma thumb on
u8 *func_0206c9d4(const char *src, u32 len) {
    u8 *s = func_0206c9f8(len + 1);
    u8 *d = s + 2;
    func_020e1294(d, src, len);
    d[len] = 0;
    return s;
}
#pragma thumb reset
