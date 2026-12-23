#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62;
    u8 x63;
} UnkStruct_02120280;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207e408;

extern UnkStruct_02120280 *sWork_util_keypad;
extern u8 kDWCUtilScreenRect[];
extern UnkPos_0207e408 kKeyPositions_util_keypad[];
extern u8 kKeySize_util_keypad[];
extern u8 kKeyCodes_util_keypad[];
extern UnkPos_0207e408 kExtraKeyPositions_util_keypad[];
extern u8 kExtraKeySize_util_keypad[];
extern u8 kExtraKeyCodes_util_keypad[];
extern UnkPos_0207e408 kButtonPositions_util_keypad[];
extern u8 kButtonSize_util_keypad[];
extern u8 kButtonCodes_util_keypad[];

void DWCUtilRect_SetPosSize(void *pos, void *size, s16 *rect);
BOOL DWCUtilInput_IsTouchReleased(void *rect);
void DWCUtilKeypad_UpdateCursor(void);

void DWCUtilKeypad_UpdateTouchEnd(void) {
    s16 rect[4];
    s32 i;

    sWork_util_keypad->x60 = 0;
    if (!DWCUtilInput_IsTouchReleased(kDWCUtilScreenRect)) {
        return;
    }
    for (i = 0; i < 10; i++) {
        DWCUtilRect_SetPosSize(&kKeyPositions_util_keypad[i], kKeySize_util_keypad, rect);
        if (DWCUtilInput_IsTouchReleased(rect)) {
            if (sWork_util_keypad->x61 != i) {
                return;
            }
            sWork_util_keypad->x60 = kKeyCodes_util_keypad[i];
            sWork_util_keypad->x63 = i;
            DWCUtilKeypad_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kExtraKeyPositions_util_keypad[i], kExtraKeySize_util_keypad, rect);
        if (DWCUtilInput_IsTouchReleased(rect)) {
            if (sWork_util_keypad->x61 != i + 10) {
                return;
            }
            sWork_util_keypad->x60 = kExtraKeyCodes_util_keypad[i];
            sWork_util_keypad->x63 = i + 10;
            DWCUtilKeypad_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kButtonPositions_util_keypad[i], kButtonSize_util_keypad, rect);
        if (DWCUtilInput_IsTouchReleased(rect)) {
            if (sWork_util_keypad->x61 != i + 12) {
                return;
            }
            sWork_util_keypad->x60 = kButtonCodes_util_keypad[i];
            sWork_util_keypad->x63 = i + 12;
            DWCUtilKeypad_UpdateCursor();
            return;
        }
    }
}

#pragma thumb reset
