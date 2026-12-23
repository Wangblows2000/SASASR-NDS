#include <nitro/types.h>

#pragma thumb on

s32 strlen(const u8 *s);
s32 DWC_Base64Decode(const u8 *src, s32 len, void *dst, s32 size);
void DWCi_ProcessRecvMatchCommand(u8 type, s32 b, s32 c, s32 d, void *buf, s32 n);

void DWCi_ProcessGPMatchCommand(s32 unused, s32 b, u8 *str) {
    u32 buf[0x80];
    s32 n;
    s32 len = strlen(str) - 1;
    if (len == 0) {
        len = 0;
    } else {
        n = DWC_Base64Decode(str + 1, len, buf, 0x200);
        if (n == -1) {
            return;
        }
        if (n % 4 != 0 || n > 0x200) {
            return;
        }
        len = n / 4;
    }
    DWCi_ProcessRecvMatchCommand(str[0], b, 0, 0, buf, len);
}

#pragma thumb reset
