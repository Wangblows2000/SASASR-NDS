// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

u32 func_02077cb8(u32 x) {
    return ((x >> 24) & 0xff) | ((x >> 8) & 0xff00) | ((x << 8) & 0xff0000) | ((x << 24) & 0xff000000);
}

#pragma thumb reset
