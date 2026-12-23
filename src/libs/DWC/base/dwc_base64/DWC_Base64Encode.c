#include <nitro/types.h>

#pragma thumb on

extern char *sBase64Digits_dwc_base64;
void MI_CpuFill8(void *p, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

s32 DWC_Base64Encode(const u8 *src, u32 len, char *dst, u32 cap) {
    u8 buf[3];
    const u8 *end;
    u32 need;
    u32 pad;
    char *p;
    u32 bits;
    u32 chars;

    need = len / 3 * 4 + ((len % 3 != 0) ? 4 : 0);
    if (dst == NULL) {
        return need;
    }
    if (cap < need) {
        return -1;
    }
    end = src + len;
    p = dst;
    while (src != end) {
        u32 n = end - src;
        bits = n * 8;
        chars = bits / 6 + ((bits % 6 != 0) ? 1 : 0);
        if ((s32)n >= 3) {
            n = 3;
        }
        MI_CpuFill8(buf, 0, 3);
        MI_CpuCopy8(src, buf, n);
        p[0] = sBase64Digits_dwc_base64[buf[0] >> 2];
        p[1] = chars >= 2 ? sBase64Digits_dwc_base64[((buf[0] << 4) & 0x3f) | (buf[1] >> 4)] : '*';
        p[2] = chars >= 3 ? sBase64Digits_dwc_base64[((buf[1] << 2) & 0x3f) | (buf[2] >> 6)] : '*';
        p[3] = chars >= 4 ? sBase64Digits_dwc_base64[buf[2] & 0x3f] : '*';
        p += 4;
        src += n;
    }
    return p - dst;
}

#pragma thumb reset
