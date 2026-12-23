#include <nitro/types.h>

#pragma thumb on

typedef struct { void *obj[2]; void *x8; } UnkStruct_02120228;
extern UnkStruct_02120228 *sWork_util_button_bar;
void DWCUtilObj_GetPosition(void *obj, int a, int *x, int *y);
void DWCUtilButtonBar_SetY(int y);
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));
void DWCUtilButtonBar_TaskWait(void *task);

void DWCUtilButtonBar_TaskSlideIn(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition(sWork_util_button_bar->x8, 0, &x, &y);
    y -= 4;
    DWCUtilButtonBar_SetY(y);
    if (y <= 0xa8) {
        DWCUtilButtonBar_SetY(0xa8);
        DWCUtilTask_SetFunction(task, DWCUtilButtonBar_TaskWait);
    }
}

#pragma thumb reset
