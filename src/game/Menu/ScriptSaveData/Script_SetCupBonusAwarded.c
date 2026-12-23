#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 *gGameData;
void SaveData_SetCupBonusAwarded(void *p, s32 a, s32 b);

void Script_SetCupBonusAwarded(s32 p0, UnkStruct_w15arg *p1) {
    s32 v;
    if (p1->mode == 1) {
        SaveData_SetCupBonusAwarded(gGameData + 0x174, p1->val[0], 1);
        return;
    }
    v = 1;
    if (p1->val[1] == 0) {
        v = 0;
    }
    SaveData_SetCupBonusAwarded(gGameData + 0x174, (*(volatile s32 **)((u8 *)p1 + 0xc))[0], v);
}

#pragma thumb reset
