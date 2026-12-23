#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x; u16 y; } UnkStruct_020fd564;
extern u8 *sWork_util_keyboard;
extern UnkStruct_020fd564 kKeyPositions_util_keyboard[];
void DWCUtilKeyboard_SetRowPosition(int a, int b, int y);
void DWCUtilKeyboard_SetKeyHighlight(int idx, int pal);

void DWCUtilKeyboard_SetPage(int id) {
    int on[2];
    int i;
    on[1] = 0;
    on[0] = 0;
    sWork_util_keyboard[0x11d] = id;
    for (i = 0; i < 4; i++) {
        DWCUtilKeyboard_SetRowPosition(id, i, kKeyPositions_util_keyboard[i * 12].y);
    }
    if (id == 2) {
        on[1] = 1;
    } else if (id == 1) {
        on[0] = 1;
    }
    DWCUtilKeyboard_SetKeyHighlight(0x2f, on[1]);
    DWCUtilKeyboard_SetKeyHighlight(0x30, on[0]);
}

#pragma thumb reset
