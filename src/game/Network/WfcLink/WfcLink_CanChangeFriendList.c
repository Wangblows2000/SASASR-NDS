/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_CanChangeFriendList();

s32 WfcLink_CanChangeFriendList(void) {
    s32 t0 = DWC_CanChangeFriendList();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
