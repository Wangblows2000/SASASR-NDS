#include <nitro/types.h>

#pragma thumb on
BOOL Pickup_FiresOnPress(int id) {
    BOOL r = TRUE;
    switch (id) {
    case 6:
    case 8:
    case 12:
    case 14:
    case 0x1d:
        r = FALSE;
        break;
    }
    return r;
}
#pragma thumb reset
