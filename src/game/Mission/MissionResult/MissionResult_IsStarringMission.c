#include <nitro/types.h>

#pragma thumb on
BOOL MissionResult_IsStarringMission(void *unused, int id) {
    if (id == 9 || id == 0x12 || id == 0x1a || id == 0x21 || id == 0x27 || id == 0x2c ||
        id == 0x30 || id == 0x33 || id == 0x35 || id == 0x36) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
