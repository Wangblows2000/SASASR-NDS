// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_CheckReplyId(UnkStruct_02076e88 *a, UnkStruct_02076e88 *b) {
    s32 ret = 0;
    AOSS_ScrambleId((u8 *)b, 8, data_0210d4dc, AOSS_StrLen(data_0210d4dc));
    if (AOSS_MemCmp((const u8 *)a, (const u8 *)b, 6) != 0) {
        ret -= 1;
    } else if (AOSS_NToHs(a->f6) + 1 != AOSS_NToHs(b->f6)) {
        ret -= 2;
    }
    return ret;
}

#pragma thumb reset
