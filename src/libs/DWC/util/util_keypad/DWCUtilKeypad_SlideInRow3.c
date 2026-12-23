#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_w179;
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

typedef struct { u8 pad0[0x34]; OamAttr_w179 *oam; } UnkStruct_02120280;
extern UnkStruct_02120280 *sWork_util_keypad;
void DWCUtilKeypad_SetRowPosition(int a, int y);
void DWCUtilKeypad_SlideInButtons(void *task);

void DWCUtilKeypad_SlideInRow3(void *task) {
    int x;
    int y;
    GetObjPos_w179(sWork_util_keypad->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x91) {
        DWCUtilKeypad_SetRowPosition(3, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(3, 0x91);
    DWCUtilKeypad_SetRowPosition(4, 0xc0);
    DWCUtilTask_SetFunction(task, DWCUtilKeypad_SlideInButtons);
}

#pragma thumb reset
