#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
} UnkStruct_0208897c;

typedef struct {
    u8 pad0[0x43];
    u8 f43;
} UnkSub_0212030c;

typedef struct {
    u8 pad0[0x8];
    UnkSub_0212030c *f8;
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;
UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);
void DWCUtilConfig_SetAutoIp(u8 a);
void DWCUtilConfig_SetAutoDns(s32 a);
void DWCUtilSettingList_DrawList(void);

void DWCUtilSettingList_SetAutoIp(u8 a) {
    s32 b;
    UnkStruct_0208897c *s = DWCUtilConfig_GetEdited();
    if (s->ff5 == a) {
        return;
    }
    if (a != 0) {
        b = sState_util_setting_list.f8->f43 != 0;
    } else {
        sState_util_setting_list.f8->f43 = s->ff6;
        b = 0;
    }
    DWCUtilConfig_SetAutoIp(a);
    DWCUtilConfig_SetAutoDns(b);
    DWCUtilSettingList_DrawList();
}

#pragma thumb reset
