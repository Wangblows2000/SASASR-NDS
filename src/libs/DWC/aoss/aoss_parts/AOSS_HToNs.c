#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on
u16 AOSS_HToNs(s32 x) {
    return (u16)((u8)(x >> 8) | ((x << 8) & 0xff00));
}
#pragma thumb reset
