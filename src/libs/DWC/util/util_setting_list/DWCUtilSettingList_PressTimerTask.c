#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u8 timer[4];    /* 0x04 */
} UnkTimers_020853f8;

void DWCUtilSettingList_DrawList(void);

void DWCUtilSettingList_PressTimerTask(void) {
    s32 i;
    u8 *t;
    for (i = 0; i < 4; i++) {
        t = (u8 *)sState_util_setting_list.f8 + i;
        if (t[4] != 0) {
            t[4]--;
            t = (u8 *)sState_util_setting_list.f8 + i;
            if (t[4] == 0) {
                DWCUtilSettingList_DrawList();
            }
        }
    }
}

#pragma thumb reset
