#include <nitro/types.h>

typedef struct {
    u8 pad0[0x11c];
    u8 x11c;
    u8 x11d;
    s8 x11e;
    u8 pad11f[2];
    u8 x121;
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d25c;

extern UnkStruct_0212027c *sWork_util_keyboard;
extern u8 kDWCUtilScreenRect[];
extern UnkPos_0207d25c kKeyPositions_util_keyboard[];
extern u8 kKeySize_util_keyboard[];
extern u8 *kPageCodes_util_keyboard[];
extern UnkPos_0207d25c kModKeyPositions_util_keyboard[];
extern UnkPos_0207d25c kModKeySizes_util_keyboard[];
extern u8 kModKeyCodes_util_keyboard[];
extern UnkPos_0207d25c kButtonPositions_util_keyboard[];
extern u8 kButtonSize_util_keyboard[];
extern u8 kButtonCodes_util_keyboard[];

void DWCUtilRect_SetPosSize(void *pos, void *size, s16 *rect);
BOOL DWCUtilInput_IsTouchReleased(void *rect);
void DWCUtilKeyboard_SetPage(int id);
void DWCUtilKeyboard_UpdateCursor(void);
void DWCUtilKeyboard_ToggleCapsLock(void);
void DWCUtilKeyboard_ToggleShift(void);

#pragma thumb on
void DWCUtilKeyboard_UpdateTouchEnd(void)
{
    s16 rect[4];
    s32 i;

    sWork_util_keyboard->x11c = 0;
    if (!DWCUtilInput_IsTouchReleased(kDWCUtilScreenRect)) {
        return;
    }
    for (i = 0; i < 0x2f; i++) {
        DWCUtilRect_SetPosSize(&kKeyPositions_util_keyboard[i], kKeySize_util_keyboard, rect);
        if (DWCUtilInput_IsTouchReleased(rect)) {
            if (sWork_util_keyboard->x11e != i) {
                return;
            }
            sWork_util_keyboard->x11c = kPageCodes_util_keyboard[sWork_util_keyboard->x11d][i];
            if (sWork_util_keyboard->x11d == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            sWork_util_keyboard->x121 = i;
            DWCUtilKeyboard_UpdateCursor();
            return;
        }
    }
    for (i = 2; i < 4; i++) {
        DWCUtilRect_SetPosSize(&kModKeyPositions_util_keyboard[i], &kModKeySizes_util_keyboard[i], rect);
        if (DWCUtilInput_IsTouchReleased(rect)) {
            if (sWork_util_keyboard->x11e != i + 0x2f) {
                return;
            }
            sWork_util_keyboard->x11c = kModKeyCodes_util_keyboard[i];
            if (sWork_util_keyboard->x11d == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            sWork_util_keyboard->x121 = i + 0x2f;
            DWCUtilKeyboard_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kButtonPositions_util_keyboard[i], kButtonSize_util_keyboard, rect);
        if (DWCUtilInput_IsTouchReleased(rect)) {
            if (sWork_util_keyboard->x11e != i + 0x33) {
                return;
            }
            sWork_util_keyboard->x11c = kButtonCodes_util_keyboard[i];
            sWork_util_keyboard->x121 = i + 0x33;
            DWCUtilKeyboard_UpdateCursor();
            return;
        }
    }
    DWCUtilRect_SetPosSize(&kModKeyPositions_util_keyboard[0], &kModKeySizes_util_keyboard[0], rect);
    if (DWCUtilInput_IsTouchReleased(rect)) {
        if (sWork_util_keyboard->x11e != 0x2f) {
            return;
        }
        DWCUtilKeyboard_ToggleCapsLock();
        sWork_util_keyboard->x121 = 0x2f;
        DWCUtilKeyboard_UpdateCursor();
        return;
    }
    DWCUtilRect_SetPosSize(&kModKeyPositions_util_keyboard[1], &kModKeySizes_util_keyboard[1], rect);
    if (DWCUtilInput_IsTouchReleased(rect)) {
        if (sWork_util_keyboard->x11e != 0x30) {
            return;
        }
        DWCUtilKeyboard_ToggleShift();
        sWork_util_keyboard->x121 = 0x30;
        DWCUtilKeyboard_UpdateCursor();
    }
}
#pragma thumb reset
