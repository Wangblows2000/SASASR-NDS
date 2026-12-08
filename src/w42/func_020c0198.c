#include <nitro/types.h>

void func_020d5174(void *dst, u8 val, u32 n);

#pragma thumb on
void func_020c0198(u16 *r, const u8 *in, s32 len, s32 n) {
    func_020d5174(r, 0, n * 2);
    in += len - 1;
    for (; len > 1; len -= 2) {
        *r++ = *in + (in[-1] << 8);
        in -= 2;
    }
    if (len > 0)
        *r = *in;
}
#pragma thumb reset
