#include <nitro/types.h>

#pragma thumb on

extern char data_0210d35c[];
u64 func_02074d34(void *o);
u32 func_02074d4c(void *o);
void func_02074fe0(u64 v, s32 bits, char *out);
s32 func_020d683c(char *buf, u32 n, const char *fmt, ...);

void func_02075024(void *o, u32 ip, char *out) {
    char a[0x18];
    char b[0x14];
    func_02074fe0(func_02074d34(o), 0x2b, &a[1]);
    func_02074fe0(func_02074d4c(o), 0x20, b);
    func_020d683c(out, 0x15, data_0210d35c, &a[1], (ip >> 24) & 0xff, (ip >> 16) & 0xff, (ip >> 8) & 0xff, ip & 0xff, b);
}

#pragma thumb reset
