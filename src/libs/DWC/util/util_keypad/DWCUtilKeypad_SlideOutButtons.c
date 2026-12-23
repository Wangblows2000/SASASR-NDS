#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_w179;
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

typedef struct { u8 pad0[0x40]; void *obj; } UnkStruct_02120280;
extern UnkStruct_02120280 *sWork_util_keypad;
OamAttr_w179 *DWCUtilObj_GetOam(void *obj, int idx);
void DWCUtilKeypad_SetRowPosition(int a, int y);
void DWCUtilKeypad_SlideOutRow3(void *task);

void DWCUtilKeypad_SlideOutButtons(void *task) {
    int x;
    int y;
    GetObjPos_w179(DWCUtilObj_GetOam(sWork_util_keypad->obj, 0), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeypad_SetRowPosition(4, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, DWCUtilKeypad_SlideOutRow3);
    }
}

#pragma thumb reset
