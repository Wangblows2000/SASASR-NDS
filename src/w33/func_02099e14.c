#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ec2c[];
s32 func_0208f5b0(const void *key, char *buf, const void *src, s32 n);
s32 func_020e4670(const char *s, char **end, s32 base);

u8 func_02099e14(u8 *p) {
    char buf[4] = {0, 0, 0, 0};
    u8 r = 0;
    if (func_0208f5b0(data_0210ec2c, buf, p + 8, 0x2f) > 0) {
        r = (u8)func_020e4670(buf, NULL, 10);
    }
    return r;
}

#pragma thumb reset
