#include <nitro/types.h>
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_rect.h"
#include "libs/DWC/util/util_task.h"

typedef struct UnkStruct_020fd47c UnkStruct_020fd47c;

struct UnkStruct_020fd47c { u16 x0; u16 x2; };

#pragma thumb on

void DWCUtilButtonBar_Create(int idx) {
    int n = kDWCUtilButtonCounts[idx];
    int i;
    sWork_util_button_bar = ((void * (*)(u32, int))DWCUtilHeap_Alloc)(0x1c, 4);
    sWork_util_button_bar->pressed = -2;
    sWork_util_button_bar->kind = idx;
    for (i = 0; i < n; i++) {
        sWork_util_button_bar->buttons[i] = DWCUtilCell_CreateObj(0, kDWCUtilButtonCells[idx][i], 1);
        DWCUtilObj_SetPriority(sWork_util_button_bar->buttons[i], -1, 1);
    }
    sWork_util_button_bar->background = DWCUtilCell_CreateObj(0, 1, 1);
    DWCUtilObj_SetPriority(sWork_util_button_bar->background, -1, 1);
    DWCUtilButtonBar_SetY(0xc0);
    sWork_util_button_bar->task = ((void * (*)(int, void (*)(void *), int, int))DWCUtilTask_Add)(0, DWCUtilButtonBar_TaskSlideIn, 0, 0x78);
}

void DWCUtilButtonBar_Close(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_button_bar) + 0x19) = 1;
    ((s32 (*)())DWCUtilTask_SetFunction)(*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_button_bar) + 0xc), (u32)DWCUtilButtonBar_TaskSlideOut, 1);
}

s32 DWCUtilButtonBar_GetPressed(void) {
    return *(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_button_bar) + 0x16);
}

void DWCUtilButtonBar_Press(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)&sWork_util_button_bar);
    if (*(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_button_bar) + 0x16) == -1) {
        *(u8 *)((u8 *)t0 + 0x16) = p0;
    }
}

void DWCUtilButtonBar_SetPressed(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_button_bar) + 0x16) = p0;
}

s32 DWCUtilButtonBar_IsClosed(void) {
    s32 t0 = *(u32 *)((u8 *)&sWork_util_button_bar);
    if (t0 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)t0 + 0x19) == 0) {
        return 1;
    }
    return 0;
}

void DWCUtilButtonBar_EnableInput(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_button_bar) + 0x18) = 0;
}

void DWCUtilButtonBar_DisableInput(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_button_bar) + 0x18) = 1;
}

void DWCUtilButtonBar_SetY(int y) {
    int n = kDWCUtilButtonCounts[sWork_util_button_bar->kind];
    int i;
    DWCUtilObj_SetPosition(sWork_util_button_bar->background, -1, 0, y);
    for (i = 0; i < n; i++) {
        DWCUtilObj_SetPosition(sWork_util_button_bar->buttons[i], -1, ((UnkStruct_020fd47c *)kDWCUtilButtonPositions)[kDWCUtilButtonSlots[sWork_util_button_bar->kind][i]].x0, y + 4);
    }
}

void DWCUtilButtonBar_TaskSlideIn(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition(sWork_util_button_bar->background, 0, (u8 *)&x, (u8 *)&y);
    y -= 4;
    DWCUtilButtonBar_SetY(y);
    if (y <= 0xa8) {
        DWCUtilButtonBar_SetY(0xa8);
        DWCUtilTask_SetFunction(task, (s32)DWCUtilButtonBar_TaskWait);
    }
}

void DWCUtilButtonBar_TaskWait(void *task) {
    sWork_util_button_bar->pressed = -1;
    sWork_util_button_bar->timer++;
    if (sWork_util_button_bar->timer >= 4) {
        sWork_util_button_bar->timer = 0;
        DWCUtilTask_SetFunction(task, (s32)DWCUtilButtonBar_TaskInput);
    }
}

void DWCUtilButtonBar_TaskInput(void) {
    s16 rect[4];
    s32 n = kDWCUtilButtonCounts[sWork_util_button_bar->kind];
    s32 i;
    s32 pal;

    if (sWork_util_button_bar->isInputDisabled == 0) {
        if (sWork_util_button_bar->pressed != -1) {
            return;
        }
        for (i = 0; i < n; i++) {
            DWCUtilRect_SetPosSize((u8 *)&kDWCUtilButtonPositions[kDWCUtilButtonSlots[sWork_util_button_bar->kind][i]], kDWCUtilButtonSize, (u8 *)rect);
            if (DWCUtilInput_IsTouchPressed((u8 *)rect)) {
                if (sWork_util_button_bar->releaseTask != NULL) {
                    break;
                }
                pal = kDWCUtilButtonCells[sWork_util_button_bar->kind][i];
                DWCUtilCell_CopyToOam(0, pal + 1, (u8 *)DWCUtilObj_GetOam(sWork_util_button_bar->buttons[i], 0));
                DWCUtilObj_SetPosition(sWork_util_button_bar->buttons[i], -1,
                              kDWCUtilButtonPositions[kDWCUtilButtonSlots[sWork_util_button_bar->kind][i]].x,
                              data_020fd47e[kDWCUtilButtonSlots[sWork_util_button_bar->kind][i]].x);
                DWCUtilObj_SetPriority(sWork_util_button_bar->buttons[i], -1, 1);
                sWork_util_button_bar->releaseTask = ((void * (*)(int, void (*)(void *), int, int))DWCUtilTask_Add)(0, DWCUtilButtonBar_TaskRelease, 0, 0x6e);
                sWork_util_button_bar->pressed = i;
                return;
            }
        }
    }
    sWork_util_button_bar->pressed = -1;
}

void DWCUtilButtonBar_TaskSlideOut(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition(sWork_util_button_bar->background, 0, (u8 *)&x, (u8 *)&y);
    y += 4;
    DWCUtilButtonBar_SetY(y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilButtonBar_TaskDestroy);
    }
}

#pragma thumb reset

