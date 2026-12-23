#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 affine; } OamAttr_r1;
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */
static inline void GetObjPos_r1(const OamAttr_r1 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

extern u8 *sWork_util_keyboard;
void DWCUtilKeyboard_SetRowPosition(int a, int b, int y);
void DWCUtilKeyboard_SlideInButtons(void *task);

void DWCUtilKeyboard_SlideInRow3(void *task) {
    int x;
    int y;
    GetObjPos_r1(*(OamAttr_r1 **)(sWork_util_keyboard + 0xc0), (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x93) {
        DWCUtilKeyboard_SetRowPosition(sWork_util_keyboard[0x11d], 3, y);
        return;
    }
    DWCUtilKeyboard_SetRowPosition(sWork_util_keyboard[0x11d], 3, 0x93);
    DWCUtilKeyboard_SetRowPosition(sWork_util_keyboard[0x11d], 4, 0xc0);
    DWCUtilTask_SetFunction(task, DWCUtilKeyboard_SlideInButtons);
}

#pragma thumb reset
