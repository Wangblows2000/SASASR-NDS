#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x0; u16 x2; } UnkStruct_020fd620;
typedef struct {
    u8 pad0[0x114];
    void *x114;
    u8 pad118[0x121 - 0x118];
    s8 x121;
} UnkStruct_0212027c;
extern UnkStruct_0212027c *sWork_util_keyboard;
extern UnkStruct_020fd620 kCursorPositions_util_keyboard[];
extern UnkStruct_020fd620 data_020fd622[];
void *DWCUtilObj_GetOam(void *obj, int a);
void DWCUtilCell_CopyToOam(int a, int b, void *c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void DWCUtilObj_SetPosition(void *obj, int a, int x, int y);

void DWCUtilKeyboard_UpdateCursor(void) {
    int c;
    switch (sWork_util_keyboard->x121) {
    case 0x2f:
        c = 0x42;
        break;
    case 0x30:
        c = 0x41;
        break;
    case 0x31:
        c = 0x43;
        break;
    case 0x32:
        c = 0x41;
        break;
    case 0x33:
    case 0x34:
        c = 0x45;
        break;
    default:
        c = 0x40;
        break;
    }
    DWCUtilCell_CopyToOam(0, c, DWCUtilObj_GetOam(sWork_util_keyboard->x114, 0));
    DWCUtilObj_SetPriority(sWork_util_keyboard->x114, -1, 2);
    DWCUtilObj_SetPosition(sWork_util_keyboard->x114, -1, kCursorPositions_util_keyboard[sWork_util_keyboard->x121].x0, data_020fd622[sWork_util_keyboard->x121].x0);
}

#pragma thumb reset
