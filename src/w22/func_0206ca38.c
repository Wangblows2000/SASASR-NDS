#include <nitro/types.h>
void func_020e29e8(char *buf, u32 n, const char *fmt, void *va);
void func_0206ca10(void *o, const char *s);
#pragma thumb on
void func_0206ca38(void *o, const char *fmt, void *va) {
    char buf[0x400];
    func_020e29e8(buf, 0x400, fmt, va);
    func_0206ca10(o, buf);
}
#pragma thumb reset
