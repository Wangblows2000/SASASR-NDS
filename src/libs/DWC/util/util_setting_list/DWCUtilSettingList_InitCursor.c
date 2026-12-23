#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;
void DWCUtilConfig_GetEdited(void);
void DWCUtil_GetSceneArgs(s32 *a, s32 *b);

void DWCUtilSettingList_InitCursor(void) {
    s32 v;
    DWCUtilConfig_GetEdited();
    DWCUtil_GetSceneArgs(NULL, &v);
    if (v == 0) {
        sState_util_setting_list.f4 = 0;
        sState_util_setting_list.f0 = 0;
        sState_util_setting_list.f2 = 0;
    }
}

#pragma thumb reset
