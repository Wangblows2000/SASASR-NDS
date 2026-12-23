// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

u32 AOSS_NToHl(u32 x) {
    return ((x >> 24) & 0xff) | ((x >> 8) & 0xff00) | ((x << 8) & 0xff0000) | ((x << 24) & 0xff000000);
}

#pragma thumb reset
