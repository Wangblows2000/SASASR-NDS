// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

s32 AOSS_InitApConfig(UnkStruct_020769b8 *s) {
    s->len = AOSS_StrLen(data_0210d4d0);
    AOSS_MemCpy((s32)s->name, (s32)data_0210d4d0, s->len);
    s->f24 = 1;
    s->len2 = AOSS_StrLen(data_0210d4dc);
    if (s->len2 > 0xd) {
        return -1;
    }
    AOSS_MemCpy((s32)s->name2, (s32)data_0210d4dc, s->len2);
    return 0;
}

#pragma thumb reset
