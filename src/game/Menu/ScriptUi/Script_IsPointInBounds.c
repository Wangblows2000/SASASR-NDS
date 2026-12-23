#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct UnkInfo_02055f00 {
    u8 pad0[0x20];
    u8 b20;
} UnkInfo_02055f00;

extern u8 gUiSceneManager[];
void UiSceneManager_GetObjectBounds(void *p, s32 a, UnkInfo_02055f00 *info);
BOOL QuadBounds_ContainsPoint(s32 a, s32 b, UnkInfo_02055f00 *info);
void ScriptVariant_SetInt(void *p, s32 v);

static inline BOOL Check_02055f00(UnkStruct_w15arg *p1, UnkInfo_02055f00 *info) {
    if (QuadBounds_ContainsPoint(p1->val[0], p1->val[1], info) && info->b20 == 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void Script_IsPointInBounds(s32 p0, UnkStruct_w15arg *p1) {
    UnkInfo_02055f00 info;
    UiSceneManager_GetObjectBounds(gUiSceneManager, p1->val[2], &info);
    ScriptVariant_SetInt(p1->f14, Check_02055f00(p1, &info));
}

#pragma thumb reset
