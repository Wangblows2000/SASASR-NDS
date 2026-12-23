#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 gUiSceneManager[];
void UiSceneManager_SetTextSource(void *o, s32 a, s32 b);

void Script_SetTextSource(s32 p0, UnkStruct_w15arg *p1) {
    UiSceneManager_SetTextSource(gUiSceneManager, p1->val[0], p1->val[1]);
}

#pragma thumb reset
