#include <nitro/types.h>

void MI_CpuFill8(void *dst, u8 val, u32 n);

#pragma thumb on
void CPSi_big_from_char(u16 *r, const u8 *in, s32 len, s32 n) {
    MI_CpuFill8(r, 0, n * 2);
    in += len - 1;
    for (; len > 1; len -= 2) {
        *r++ = *in + (in[-1] << 8);
        in -= 2;
    }
    if (len > 0)
        *r = *in;
}
#pragma thumb reset
