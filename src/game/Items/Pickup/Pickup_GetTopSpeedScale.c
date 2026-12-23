#include <nitro/types.h>

#pragma thumb on
void Pickup_GetTopSpeedScale(fx32 *out, int id) {
    *out = 0x1000;
    switch (id) {
    case 0x14:
        *out = 0x14cd;
        break;
    case 0x17:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1d:
    case 0x1f:
        *out = 0x119a;
        break;
    }
}
#pragma thumb reset
