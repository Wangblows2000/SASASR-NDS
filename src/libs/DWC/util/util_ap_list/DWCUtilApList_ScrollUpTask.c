#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *f38;      /* 0x38 */
    u8 pad3c[4];
    u16 h40;        /* 0x40 */
    u8 pad42[0x11];
    u8 f53;         /* 0x53 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
void DWCUtilScrollBar_Disable(void);
void DWCUtilCursor_Hide(void);
s32 FX_ModS32(s32 a, s32 b);
s32 FX_DivS32(s32 a, s32 b);
void DWCUtilApList_DrawList(void);
void DWCUtilApList_SetIconPositions(void);
void DWCUtilScrollBar_SetPosition(s32 a);
void DWCUtilScrollBar_Enable(void);
void DWCUtilApList_DrawCursor(void);
void DWCUtilTask_DeleteLater(s32 a, void *task);

static inline void finish(void *task) {
    DWCUtilScrollBar_SetPosition(FX_DivS32(sState_util_ap_list.f2 * sState_util_ap_list.obj->f53, sState_util_ap_list.obj->h40));
    DWCUtilScrollBar_Enable();
    DWCUtilApList_DrawCursor();
    sState_util_ap_list.obj->f38 = NULL;
    DWCUtilTask_DeleteLater(0, task);
}

void DWCUtilApList_ScrollUpTask(void *task) {
    s32 rem;
    s32 step;
    DWCUtilScrollBar_Disable();
    DWCUtilCursor_Hide();
    if (sState_util_ap_list.f2 > 4) {
        sState_util_ap_list.f2 -= 4;
    } else {
        sState_util_ap_list.f2 = 0;
    }
    step = 0x1c;
    rem = FX_ModS32(sState_util_ap_list.f2, step);
    if (rem == 0x18) {
        DWCUtilApList_DrawList();
        return;
    }
    if (rem > 0x18) {
        sState_util_ap_list.f2 += (u16)(step - rem);
        rem = 0;
    }
    DWCUtilApList_SetIconPositions();
    if (rem == 0) {
        finish(task);
    }
}

#pragma thumb reset
