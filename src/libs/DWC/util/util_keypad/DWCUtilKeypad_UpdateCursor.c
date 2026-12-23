#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x0; u16 x2; } UnkStruct_020fd844;
typedef struct {
    u8 pad0[0x58];
    void *x58;
    u8 pad5c[0x63 - 0x5c];
    s8 x63;
} UnkStruct_02120280;
extern UnkStruct_02120280 *sWork_util_keypad;
extern UnkStruct_020fd844 kCursorPositions_util_keypad[];
extern UnkStruct_020fd844 data_020fd846[];
void *DWCUtilObj_GetOam(void *obj, int a);
void DWCUtilCell_CopyToOam(int a, int b, void *c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void DWCUtilObj_SetPosition(void *obj, int a, int x, int y);

void DWCUtilKeypad_UpdateCursor(void) {
    int c = 0x44;
    if (sWork_util_keypad->x63 > 11) {
        c = 0x45;
    }
    DWCUtilCell_CopyToOam(0, c, DWCUtilObj_GetOam(sWork_util_keypad->x58, 0));
    DWCUtilObj_SetPriority(sWork_util_keypad->x58, -1, 2);
    DWCUtilObj_SetPosition(sWork_util_keypad->x58, -1, kCursorPositions_util_keypad[sWork_util_keypad->x63].x0, data_020fd846[sWork_util_keypad->x63].x0);
}

#pragma thumb reset
