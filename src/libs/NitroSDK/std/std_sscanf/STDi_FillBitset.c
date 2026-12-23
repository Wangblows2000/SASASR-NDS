#include <nitro/types.h>

#pragma thumb on
void STDi_FillBitset(u32 *bm, u32 start, u32 end)
{
    u32 w;
    u32 m;
    u32 me;
    if (start < end) {
        me = (1 << (end & 0x1f)) - 1;
        do {
            w = start >> 5;
            m = ~0u << (start & 0x1f);
            start = (w + 1) << 5;
            if (start > end) {
                m &= me;
            }
            bm[w] |= m;
        } while (start < end);
    }
}
#pragma thumb reset
