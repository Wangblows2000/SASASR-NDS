#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    void *f8;
    u8 padc[0x14 - 0xc];
    void *f14;
} UnkSub_0212030c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_0212030c *f8;
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;
extern u16 kRowScreenOffset_util_setting_list[];
s32 FX_DivS32(s32 a, s32 b);
void DWCUtilText_Clear(void *w, s32 a);
void DWCUtilSettingList_DrawRowText(s32 a, s32 b);
void DWCUtilBg_CopyToScreenBuffer(void *p, s32 a, s32 b, s32 c);
void DWCUtilSettingList_DrawRowButtons(s32 a, s32 b);
void DWCUtilBg_RequestScreenUpload(void);
void DWCUtilText_RequestUpload(void *w);
void DWCUtilSettingList_SetSpritePositions(void);

void DWCUtilSettingList_DrawList(void) {
    s32 i;
    s32 k;
    s32 base;
    base = FX_DivS32(sState_util_setting_list.f4, 0x1d);
    DWCUtilText_Clear(sState_util_setting_list.f8->f14, 0);
    for (i = 0, k = base; i < 5; i++, k++) {
        DWCUtilSettingList_DrawRowText(k, i);
    }
    DWCUtilBg_CopyToScreenBuffer((u16 *)sState_util_setting_list.f8->f8 + kRowScreenOffset_util_setting_list[base], 0, 0x1e, 0x13);
    for (i = 0; i < 5; i++, base++) {
        DWCUtilSettingList_DrawRowButtons(base, i);
    }
    DWCUtilBg_RequestScreenUpload();
    DWCUtilText_RequestUpload(sState_util_setting_list.f8->f14);
    DWCUtilSettingList_SetSpritePositions();
}

#pragma thumb reset
