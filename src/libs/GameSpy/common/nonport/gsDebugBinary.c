#include <nitro/types.h>

#pragma thumb on

extern char data_0210f198[];

void HexEncode16(const u8 *data, char *out, u32 len);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

void gsDebugBinary(s32 type, s32 cat, s32 level, const u8 *data, s32 len) {
    char buf[0x50];
    s32 n;
    s32 rem = len;
    while (rem > 0) {
        n = rem < 16 ? rem : 16;
        HexEncode16(data, buf, n);
        gsDebugFormat(type, cat, level, data_0210f198, buf);
        rem -= n;
        data += n;
    }
}

#pragma thumb reset
