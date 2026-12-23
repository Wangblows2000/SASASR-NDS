#include <nitro/types.h>
#include "base.h"

typedef struct UnkObj_0212030c_DWCUtilSettingList_ScrollUpTask UnkObj_0212030c_DWCUtilSettingList_ScrollUpTask;
typedef struct UnkSub_0212030c UnkSub_0212030c;

struct UnkSub_0212030c {
    u8 pad0[0x8];
    void *f8;           /* 0x08 */
    u8 padc[0x14 - 0xc];
    void *f14;          /* 0x14 window */
    u32 *f18[5];        /* 0x18 oam */
    u32 *f2c;           /* 0x2c */
    u32 *f30;           /* 0x30 */
    u32 f34;            /* 0x34 */
    u32 f38;            /* 0x38 */
    u8 pad3c[0x43 - 0x3c];
    u8 f43;             /* 0x43 */
    u8 f44;             /* 0x44 */
};

struct UnkObj_0212030c_DWCUtilSettingList_ScrollUpTask {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;             /* 0x04 scroll position */
    u8 pad6[2];
    UnkSub_0212030c *f8; /* 0x08 */
};

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

extern UnkObj_0212030c_DWCUtilSettingList_ScrollUpTask sState_util_setting_list;

s32 FX_ModS32(s32 a, s32 b); /* a % b */

#pragma thumb on

void DWCUtilScrollBar_Disable(void);
void DWCUtilCursor_Hide(void);
void DWCUtilSettingList_DrawList(void);
void DWCUtilSettingList_SetSpritePositions(void);
void DWCUtilScrollBar_SetPosition(s32 a);
void DWCUtilScrollBar_Enable(void);
void DWCUtilSettingList_UpdateCursorItem(void);
void DWCUtilTask_DeleteLater(void *p, void *cb);

void DWCUtilSettingList_ScrollUpTask(void *cb) {
    s32 r;
    DWCUtilScrollBar_Disable();
    DWCUtilCursor_Hide();
    if (sState_util_setting_list.f4 > 6) {
        sState_util_setting_list.f4 -= 6;
    } else {
        sState_util_setting_list.f4 = 0;
    }
    r = FX_ModS32(sState_util_setting_list.f4, 0x1d);
    if (r == 0x17) {
        DWCUtilSettingList_DrawList();
        return;
    }
    if (r > 0x17) {
        sState_util_setting_list.f4 += (u16)(0x1d - r);
        r = 0;
    }
    DWCUtilSettingList_SetSpritePositions();
    if (r == 0) {
        DWCUtilScrollBar_SetPosition(sState_util_setting_list.f4 * 0x37 / 0x91);
        DWCUtilScrollBar_Enable();
        DWCUtilSettingList_UpdateCursorItem();
        sState_util_setting_list.f8->f38 = 0;
        DWCUtilTask_DeleteLater(NULL, cb);
    }
}

#pragma thumb reset
