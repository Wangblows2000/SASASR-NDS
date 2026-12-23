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
} UnkStruct_02120228;
extern UnkStruct_02120228 *sWork_util_button_bar;
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));
void DWCUtilButtonBar_TaskInput(void *task);

void DWCUtilButtonBar_TaskWait(void *task) {
    sWork_util_button_bar->x16 = -1;
    sWork_util_button_bar->x14++;
    if (sWork_util_button_bar->x14 >= 4) {
        sWork_util_button_bar->x14 = 0;
        DWCUtilTask_SetFunction(task, DWCUtilButtonBar_TaskInput);
    }
}

#pragma thumb reset
