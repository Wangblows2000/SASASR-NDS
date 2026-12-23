#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x61];
    s8 x61;
    u8 pad62[4];
    u8 x66;
    u8 x67;
    u8 x68;
} UnkStruct_02120280;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207e2e4;

extern UnkStruct_02120280 *sWork_util_keypad;
extern u8 kDWCUtilScreenRect[];
extern UnkPos_0207e2e4 kKeyPositions_util_keypad[];
extern u8 kKeySize_util_keypad[];
extern UnkPos_0207e2e4 kExtraKeyPositions_util_keypad[];
extern u8 kExtraKeySize_util_keypad[];
extern UnkPos_0207e2e4 kButtonPositions_util_keypad[];
extern u8 kButtonSize_util_keypad[];

void DWCUtilRect_SetPosSize(void *pos, void *size, s16 *rect);
BOOL DWCUtilInput_IsTouchPressed(void *rect);
void DWCUtilSound_PlaySe(s32 se);

void DWCUtilKeypad_UpdateTouchStart(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        return;
    }
    sWork_util_keypad->x61 = -1;
    for (i = 0; i < 10; i++) {
        DWCUtilRect_SetPosSize(&kKeyPositions_util_keypad[i], kKeySize_util_keypad, rect);
        if (DWCUtilInput_IsTouchPressed(rect)) {
            if (sWork_util_keypad->x67 == 0) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(0);
            sWork_util_keypad->x61 = i;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kExtraKeyPositions_util_keypad[i], kExtraKeySize_util_keypad, rect);
        if (DWCUtilInput_IsTouchPressed(rect)) {
            if ((i == 0 && sWork_util_keypad->x66 == 0) || (i == 1 && sWork_util_keypad->x68 == 0)) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(0);
            sWork_util_keypad->x61 = i + 10;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kButtonPositions_util_keypad[i], kButtonSize_util_keypad, rect);
        if (DWCUtilInput_IsTouchPressed(rect)) {
            DWCUtilSound_PlaySe(0);
            sWork_util_keypad->x61 = i + 12;
            return;
        }
    }
}

#pragma thumb reset
