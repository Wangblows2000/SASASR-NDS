#include <nitro/types.h>

extern const char data_02113720[];
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void SOC_U32to4U8(u32 addr, u8 *out);
s32 OS_SNPrintf(char *dst, u32 size, const char *fmt, ...);

#pragma thumb on

char *SOC_InetNtoP(s32 af, const void *src, char *dst, u32 size) {
    u32 addr;
    u8 b[4];

    if (af != 2) {
        return NULL;
    }
    if (size < 16) {
        return NULL;
    }
    MI_CpuCopy8(src, &addr, 4);
    SOC_U32to4U8(addr, b);
    OS_SNPrintf(dst, 16, data_02113720, b[3], b[2], b[1], b[0]);
    return dst;
}

#pragma thumb reset
