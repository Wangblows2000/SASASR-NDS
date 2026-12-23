#include <nitro/types.h>

void *CPSi_TcpReadRaw(u32 *n, void *s);
void CPSi_SocConsumeRaw(u32 n, void *s);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#pragma thumb on
s32 tcp_read_raw_nbytes(u8 *dst, s32 len, void *s) {
    u32 n;
    void *p;
    do {
        p = CPSi_TcpReadRaw(&n, s);
        if (n == 0)
            return -1;
        if (n > len)
            n = len;
        MI_CpuCopy8(p, dst, n);
        CPSi_SocConsumeRaw(n, s);
        len -= n;
        dst += n;
    } while (len > 0);
    return 0;
}
#pragma thumb reset
