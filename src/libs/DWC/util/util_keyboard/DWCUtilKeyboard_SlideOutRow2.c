#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_w179;
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

extern u8 *sWork_util_keyboard;
void DWCUtilKeyboard_SetRowPosition(int a, int b, int y);
void DWCUtilKeyboard_SlideOutRow1(void *task);

void DWCUtilKeyboard_SlideOutRow2(void *task) {
    int x;
    int y;
    GetObjPos_w179(*(OamAttr_w179 **)(sWork_util_keyboard + 0x90), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeyboard_SetRowPosition(sWork_util_keyboard[0x11d], 2, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, DWCUtilKeyboard_SlideOutRow1);
    }
}

#pragma thumb reset
