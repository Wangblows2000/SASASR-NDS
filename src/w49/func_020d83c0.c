#include <nitro/types.h>
#include "w49/valarm.h"

#pragma thumb on

u32 func_020d83c0(s32 vcount) {
    u32 enabled = func_020d83fc();
    if (vcount < data_02129a64.prevVCount) {
        data_02129a64.frameCount++;
    }
    data_02129a64.prevVCount = vcount;
    func_020d8410(enabled);
    return data_02129a64.frameCount;
}

#pragma thumb reset
