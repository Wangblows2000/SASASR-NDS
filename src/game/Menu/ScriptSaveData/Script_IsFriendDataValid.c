#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { u8 b[0xc]; } UnkE_020535ec;
typedef struct { u8 pad[0x2ac]; UnkE_020535ec tab[1]; } UnkG_020535ec;
extern UnkG_020535ec *gGameData;
BOOL DWC_IsValidFriendData(UnkE_020535ec *e);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_IsFriendDataValid(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode > 0) {
        if (DWC_IsValidFriendData(&gGameData->tab[p1->val[0]])) {
            ScriptVariant_SetInt(p1->f14, 1);
        } else {
            ScriptVariant_SetInt(p1->f14, 0);
        }
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset
