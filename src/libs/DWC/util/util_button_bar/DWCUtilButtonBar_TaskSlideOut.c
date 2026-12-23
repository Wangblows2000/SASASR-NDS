#include <nitro/types.h>

#pragma thumb on

typedef struct { void *obj[2]; void *x8; } UnkStruct_02120228;
extern UnkStruct_02120228 *sWork_util_button_bar;
void DWCUtilObj_GetPosition(void *obj, int a, int *x, int *y);
void DWCUtilButtonBar_SetY(int y);
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));
void DWCUtilButtonBar_TaskDestroy(void *task);

void DWCUtilButtonBar_TaskSlideOut(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition(sWork_util_button_bar->x8, 0, &x, &y);
    y += 4;
    DWCUtilButtonBar_SetY(y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, DWCUtilButtonBar_TaskDestroy);
    }
}

#pragma thumb reset
