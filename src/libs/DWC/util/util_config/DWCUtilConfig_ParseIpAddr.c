#include <nitro/types.h>

#pragma thumb on

void MI_CpuFill8(void *dst, u8 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 atoi(const u8 *s);

void DWCUtilConfig_ParseIpAddr(const u8 *src, u8 *dst) {
    u8 buf[4];
    s32 i;
    s32 j;
    MI_CpuFill8(buf, 0, 4);
    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(src + i * 3, buf, 3);
        for (j = 0; j < 3; j++) {
            if (buf[j] != 0) {
                break;
            }
            buf[j] = ' ';
        }
        dst[i] = atoi(buf);
    }
}

#pragma thumb reset
