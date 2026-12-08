#include <nitro/types.h>

#pragma thumb on

extern char data_0210f198[];

void func_0209c598(const u8 *data, char *out, u32 len);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);

void func_0209c620(s32 type, s32 cat, s32 level, const u8 *data, s32 len) {
    char buf[0x50];
    s32 n;
    s32 rem = len;
    while (rem > 0) {
        n = rem < 16 ? rem : 16;
        func_0209c598(data, buf, n);
        func_0209c578(type, cat, level, data_0210f198, buf);
        rem -= n;
        data += n;
    }
}

#pragma thumb reset
