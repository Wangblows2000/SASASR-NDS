/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_TryLockCard();

s32 CARDi_TryLockCardCondition(u8 *p0) {
    s32 t0 = OS_TryLockCard(*(u16 *)p0);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
