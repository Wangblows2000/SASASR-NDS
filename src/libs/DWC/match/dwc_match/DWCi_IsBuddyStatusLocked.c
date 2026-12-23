#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ec2c[];
s32 DWC_GetCommonValueString(const void *key, char *buf, const void *src, s32 n);
s32 strtoul(const char *s, char **end, s32 base);

u8 DWCi_IsBuddyStatusLocked(u8 *p) {
    char buf[4] = {0, 0, 0, 0};
    u8 r = 0;
    if (DWC_GetCommonValueString(data_0210ec2c, buf, p + 8, 0x2f) > 0) {
        r = (u8)strtoul(buf, NULL, 10);
    }
    return r;
}

#pragma thumb reset
