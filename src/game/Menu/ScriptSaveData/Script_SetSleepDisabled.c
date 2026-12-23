#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 *gPad;

void Script_SetSleepDisabled(s32 p0, UnkStruct_w15arg *p1) {
    gPad[0x50] = p1->val[0] ? TRUE : FALSE;
}

#pragma thumb reset
