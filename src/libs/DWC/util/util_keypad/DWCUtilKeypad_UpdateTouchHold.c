#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62[3];
    u8 x65;
    u8 x66;
} UnkStruct_02120280;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207e528;

extern UnkStruct_02120280 *sWork_util_keypad;
extern u8 kDWCUtilScreenRect[];
extern UnkPos_0207e528 kKeyPositions_util_keypad[];
extern u8 kKeySize_util_keypad[];
extern UnkPos_0207e528 kExtraKeyPositions_util_keypad[];
extern u8 kExtraKeySize_util_keypad[];
extern UnkPos_0207e528 kButtonPositions_util_keypad[];
extern u8 kButtonSize_util_keypad[];

void DWCUtilRect_SetPosSize(void *pos, void *size, s16 *rect);
BOOL DWCUtilInput_IsTouchHeld(void *rect);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilKeypad_SetHighlightedKey(s32 sel);

void DWCUtilKeypad_UpdateTouchHold(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchHeld(kDWCUtilScreenRect)) {
        goto fail;
    }
    for (i = 0; i < 10; i++) {
        DWCUtilRect_SetPosSize(&kKeyPositions_util_keypad[i], kKeySize_util_keypad, rect);
        if (DWCUtilInput_IsTouchHeld(rect)) {
            if (sWork_util_keypad->x61 != i) {
                goto fail;
            }
            DWCUtilKeypad_SetHighlightedKey(i);
            goto clear;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kExtraKeyPositions_util_keypad[i], kExtraKeySize_util_keypad, rect);
        if (DWCUtilInput_IsTouchHeld(rect)) {
            if (sWork_util_keypad->x61 != i + 10) {
                goto fail;
            }
            DWCUtilKeypad_SetHighlightedKey(i + 10);
            if (i != 0) {
                goto clear;
            }
            sWork_util_keypad->x65++;
            if (sWork_util_keypad->x65 >= 0x28) {
                if (sWork_util_keypad->x66 == 0) {
                    DWCUtilSound_PlaySe(9);
                    sWork_util_keypad->x61 = -1;
                    return;
                }
                sWork_util_keypad->x60 = 0x10;
                sWork_util_keypad->x65 -= 7;
            }
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kButtonPositions_util_keypad[i], kButtonSize_util_keypad, rect);
        if (DWCUtilInput_IsTouchHeld(rect)) {
            if (sWork_util_keypad->x61 != i + 12) {
                goto fail;
            }
            DWCUtilKeypad_SetHighlightedKey(i + 12);
            goto clear;
        }
    }
fail:
    DWCUtilKeypad_SetHighlightedKey(-1);
clear:
    sWork_util_keypad->x65 = 0;
}

#pragma thumb reset
