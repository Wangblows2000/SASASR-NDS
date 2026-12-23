#include <nitro/types.h>

#pragma thumb on

extern u8 *sWork_util_keyboard;
void DWCUtilObj_GetPosition(void *obj, int a, int *x, int *y);
void DWCUtilKeyboard_SetRowPosition(int a, int b, int y);
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));
void DWCUtilKeyboard_UpdateCursor(void);
void DWCUtilKeyboard_Update(void *task);

void DWCUtilKeyboard_SlideInButtons(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition(*(void **)(sWork_util_keyboard + 0xfc), 0, &x, &y);
    y -= 0xc;
    if (y > 0xaa) {
        DWCUtilKeyboard_SetRowPosition(sWork_util_keyboard[0x11d], 4, y);
        return;
    }
    DWCUtilKeyboard_SetRowPosition(sWork_util_keyboard[0x11d], 4, 0xaa);
    DWCUtilKeyboard_UpdateCursor();
    DWCUtilTask_SetFunction(task, DWCUtilKeyboard_Update);
}

#pragma thumb reset
