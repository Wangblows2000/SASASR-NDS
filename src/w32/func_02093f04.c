#include <nitro/types.h>

#pragma thumb on

s32 func_020e378c(const u8 *s);
s32 func_020755c8(const u8 *src, s32 len, void *dst, s32 size);
void func_02095110(u8 type, s32 b, s32 c, s32 d, void *buf, s32 n);

void func_02093f04(s32 unused, s32 b, u8 *str) {
    u32 buf[0x80];
    s32 n;
    s32 len = func_020e378c(str) - 1;
    if (len == 0) {
        len = 0;
    } else {
        n = func_020755c8(str + 1, len, buf, 0x200);
        if (n == -1) {
            return;
        }
        if (n % 4 != 0 || n > 0x200) {
            return;
        }
        len = n / 4;
    }
    func_02095110(str[0], b, 0, 0, buf, len);
}

#pragma thumb reset
