#include <nitro/types.h>

#pragma thumb on

u64 _ll_udiv(u64 a, u64 b);

u32 NNS_SndArcStrmGetCurrentPlayingPos(u8 **p) {
    u8 *o;
    if (*(u8 *volatile *)p == 0) {
        return 0;
    }
    o = *p;
    return _ll_udiv((u64)*(u32 *)(o + 0x168) * 1000ULL, *(u16 *)(o + 0xcc));
}

#pragma thumb reset
