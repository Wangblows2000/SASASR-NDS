#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 sCreditsMusicEnabled;

void Script_SetCreditsMusicEnabled(s32 p0, UnkStruct_w15arg *p1) {
    sCreditsMusicEnabled = p1->val[0] ? TRUE : FALSE;
}

#pragma thumb reset
