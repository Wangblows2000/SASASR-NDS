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

typedef struct { u8 pad0[0x1c]; OamAttr_r1 *oam; } UnkStruct_02120280;
extern UnkStruct_02120280 *sWork_util_keypad;
void DWCUtilKeypad_SetRowPosition(int a, int y);
void DWCUtilKeypad_SlideInRow2(void *task);

void DWCUtilKeypad_SlideInRow1(void *task) {
    int x;
    int y;
    GetObjPos_r1(sWork_util_keypad->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x63) {
        DWCUtilKeypad_SetRowPosition(1, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(1, 0x63);
    DWCUtilKeypad_SetRowPosition(2, 0xc0);
    DWCUtilTask_SetFunction(task, DWCUtilKeypad_SlideInRow2);
}

#pragma thumb reset
