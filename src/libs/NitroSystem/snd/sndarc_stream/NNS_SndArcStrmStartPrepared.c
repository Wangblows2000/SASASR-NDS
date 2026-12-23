#include <nitro/types.h>
#pragma thumb on
void NNS_SndArcStrmStartPrepared(u8 **p) {
    if (*p != 0) {
        *(u32 *)(*(u8 *volatile *)p + 0x118) |= 4;
    }
}
#pragma thumb reset
