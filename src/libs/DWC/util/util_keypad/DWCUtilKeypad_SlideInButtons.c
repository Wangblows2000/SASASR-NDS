#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; void *x40; } UnkStruct_02120280;
extern UnkStruct_02120280 *sWork_util_keypad;
void DWCUtilObj_GetPosition(void *obj, int a, int *x, int *y);
void DWCUtilKeypad_SetRowPosition(int a, int y);
void DWCUtilKeypad_UpdateCursor(void);
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));
void DWCUtilKeypad_Update(void *task);

void DWCUtilKeypad_SlideInButtons(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition(sWork_util_keypad->x40, 0, &x, &y);
    y -= 0xc;
    if (y > 0xaa) {
        DWCUtilKeypad_SetRowPosition(4, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(4, 0xaa);
    DWCUtilKeypad_UpdateCursor();
    DWCUtilTask_SetFunction(task, DWCUtilKeypad_Update);
}

#pragma thumb reset
