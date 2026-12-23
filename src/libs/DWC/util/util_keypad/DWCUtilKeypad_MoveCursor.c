#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x63];
    s8 x63;
    s8 x64;
} UnkStruct_02120280;
extern UnkStruct_02120280 *sWork_util_keypad;
extern s8 kNavigation_util_keypad[][4];
void DWCUtilKeypad_UpdateCursor(void);
void DWCUtilSound_PlaySe(int se);

void DWCUtilKeypad_MoveCursor(int dir) {
    s8 old = sWork_util_keypad->x63;
    sWork_util_keypad->x63 = kNavigation_util_keypad[old][dir];
    if (sWork_util_keypad->x63 == 13 && (dir == 1 || dir == 3)) {
        sWork_util_keypad->x64 = old;
    } else if (sWork_util_keypad->x63 == -1) {
        if (sWork_util_keypad->x64 == 1 || sWork_util_keypad->x64 == 10) {
            sWork_util_keypad->x63 = 10;
        } else {
            sWork_util_keypad->x63 = 11;
        }
    } else if (sWork_util_keypad->x63 == -2) {
        if (sWork_util_keypad->x64 == 1 || sWork_util_keypad->x64 == 10) {
            sWork_util_keypad->x63 = 1;
        } else {
            sWork_util_keypad->x63 = 2;
        }
    }
    DWCUtilKeypad_UpdateCursor();
    DWCUtilSound_PlaySe(8);
}

#pragma thumb reset
