#include <nitro/types.h>
#include <w44/sndsys.h>

#pragma thumb on

void func_020d913c(u32 mask, u32 flags);

BOOL func_020c65fc(u32 mask) {
    if (mask == 0) {
        return TRUE;
    }
    if (data_021263a4.chMask & mask) {
        return FALSE;
    }
    func_020d913c(mask, 0);
    data_021263a4.chMask |= mask;
    return TRUE;
}

#pragma thumb reset
