#include <nitro/types.h>

#pragma thumb on
BOOL Pickup_CanFireBackwards(int id) {
    BOOL r = FALSE;
    switch (id) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
        r = TRUE;
        break;
    }
    return r;
}
#pragma thumb reset
