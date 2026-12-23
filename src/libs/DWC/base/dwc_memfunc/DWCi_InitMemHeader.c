#include <nitro/types.h>

#pragma thumb on
u8 *DWCi_InitMemHeader(u8 *o, u32 v) {
    *(u32 *)(o + 0) = 0x4457434d;
    *(u32 *)(o + 4) = v;
    return o + 0x20;
}
#pragma thumb reset
