#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];
    void *x8;
    void *xc;
    void *x10;
    u16 x14;
    s8 x16;
    u8 x17;
    u8 x18;
} UnkStruct_02120228;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_020fd47c;

extern UnkStruct_02120228 *sWork_util_button_bar;
extern u8 kDWCUtilButtonCounts[];
extern UnkPos_020fd47c kDWCUtilButtonPositions[];
extern u8 kDWCUtilButtonSlots[][2];
extern u8 kDWCUtilButtonSize[];
extern u8 kDWCUtilButtonCells[][2];
extern UnkPos_020fd47c data_020fd47e[];

void DWCUtilRect_SetPosSize(UnkPos_020fd47c *pos, u8 *size, s16 *rect);
BOOL DWCUtilInput_IsTouchPressed(s16 *rect);
void *DWCUtilObj_GetOam(void *obj, int a);
void DWCUtilCell_CopyToOam(int a, int b, void *c);
void DWCUtilObj_SetPosition(void *obj, int a, int x, int y);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void *DWCUtilTask_Add(int a, void (*fn)(void *), int b, int prio);
void DWCUtilButtonBar_TaskRelease(void *task);

void DWCUtilButtonBar_TaskInput(void) {
    s16 rect[4];
    s32 n = kDWCUtilButtonCounts[sWork_util_button_bar->x17];
    s32 i;
    s32 pal;

    if (sWork_util_button_bar->x18 == 0) {
        if (sWork_util_button_bar->x16 != -1) {
            return;
        }
        for (i = 0; i < n; i++) {
            DWCUtilRect_SetPosSize(&kDWCUtilButtonPositions[kDWCUtilButtonSlots[sWork_util_button_bar->x17][i]], kDWCUtilButtonSize, rect);
            if (DWCUtilInput_IsTouchPressed(rect)) {
                if (sWork_util_button_bar->x10 != NULL) {
                    break;
                }
                pal = kDWCUtilButtonCells[sWork_util_button_bar->x17][i];
                DWCUtilCell_CopyToOam(0, pal + 1, DWCUtilObj_GetOam(sWork_util_button_bar->obj[i], 0));
                DWCUtilObj_SetPosition(sWork_util_button_bar->obj[i], -1,
                              kDWCUtilButtonPositions[kDWCUtilButtonSlots[sWork_util_button_bar->x17][i]].x,
                              data_020fd47e[kDWCUtilButtonSlots[sWork_util_button_bar->x17][i]].x);
                DWCUtilObj_SetPriority(sWork_util_button_bar->obj[i], -1, 1);
                sWork_util_button_bar->x10 = DWCUtilTask_Add(0, DWCUtilButtonBar_TaskRelease, 0, 0x6e);
                sWork_util_button_bar->x16 = i;
                return;
            }
        }
    }
    sWork_util_button_bar->x16 = -1;
}

#pragma thumb reset
