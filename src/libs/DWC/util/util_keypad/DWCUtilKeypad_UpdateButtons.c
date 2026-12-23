#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62;
    s8 x63;
    u8 pad64[2];
    u8 x66;
    u8 x67;
    u8 x68;
    u8 x69;
} UnkStruct_02120280;

extern UnkStruct_02120280 *sWork_util_keypad;
extern u8 kKeyCodes_util_keypad[];
extern u8 kExtraKeyCodes_util_keypad[];
extern u8 kButtonCodes_util_keypad[];

BOOL DWCUtilInput_IsKeyRepeated(s32 key);
BOOL DWCUtilInput_IsKeyPressed(s32 key);
BOOL DWCUtilInput_IsKeyReleased(s32 key);
void DWCUtilKeypad_MoveCursor(s32 n);
void DWCUtilSound_PlaySe(s32 se);

void DWCUtilKeypad_UpdateButtons(void) {
    if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilKeypad_MoveCursor(0);
    }
    if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilKeypad_MoveCursor(1);
    }
    if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilKeypad_MoveCursor(2);
    }
    if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilKeypad_MoveCursor(3);
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        UnkStruct_02120280 *p = sWork_util_keypad;
        s32 n = p->x63;
        if (n < 10) {
            if (p->x67 != 0) {
                p->x60 = kKeyCodes_util_keypad[n];
            } else {
                DWCUtilSound_PlaySe(9);
            }
            return;
        } else if (n - 10 < 2) {
            if ((n - 10 == 0 && p->x66 == 0) || (n - 10 == 1 && p->x68 == 0)) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            p->x60 = kExtraKeyCodes_util_keypad[(u32)(n - 10)];
            return;
        } else {
            p->x60 = kButtonCodes_util_keypad[(u32)(n - 12)];
        }
    }
    if (DWCUtilInput_IsKeyRepeated(2)) {
        if (sWork_util_keypad->x66 == 0) {
            if (sWork_util_keypad->x69 == 0) {
                DWCUtilSound_PlaySe(9);
                sWork_util_keypad->x69 = 1;
            }
            return;
        }
        sWork_util_keypad->x60 = 0x10;
    } else if (DWCUtilInput_IsKeyReleased(2)) {
        sWork_util_keypad->x69 = 0;
    }
}

#pragma thumb reset
