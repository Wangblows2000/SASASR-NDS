#include <nitro/types.h>

typedef struct {
    u8 pad0[0x11c];
    u8 x11c;
    u8 x11d;
    s8 x11e;
    u8 pad11f[2];
    s8 x121;
    u8 x122;
    u8 x123;
    u8 x124;
    u8 x125;
} UnkStruct_0212027c;

extern UnkStruct_0212027c *sWork_util_keyboard;
extern u8 *kPageCodes_util_keyboard[];
extern u8 kModKeyCodes_util_keyboard[];
extern u8 kButtonCodes_util_keyboard[];

BOOL DWCUtilInput_IsKeyRepeated(int key);
BOOL DWCUtilInput_IsKeyPressed(int key);
BOOL DWCUtilInput_IsKeyReleased(int key);
void DWCUtilKeyboard_MoveCursor(int dir);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilKeyboard_SetPage(int id);
void DWCUtilKeyboard_ToggleCapsLock(void);
void DWCUtilKeyboard_ToggleShift(void);

#pragma thumb on
void DWCUtilKeyboard_UpdateButtons(void)
{
    int sel;

    if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilKeyboard_MoveCursor(0);
    }
    if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilKeyboard_MoveCursor(1);
    }
    if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilKeyboard_MoveCursor(2);
    }
    if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilKeyboard_MoveCursor(3);
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        sel = sWork_util_keyboard->x121;
        if (sel < 0x2f) {
            if (sWork_util_keyboard->x124 == 0) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            sWork_util_keyboard->x11c = kPageCodes_util_keyboard[sWork_util_keyboard->x11d][sel];
            if (sWork_util_keyboard->x11d == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            return;
        }
        if (sel - 0x2f < 4) {
            switch (sel - 0x2f) {
            case 0:
                DWCUtilKeyboard_ToggleCapsLock();
                return;
            case 1:
                DWCUtilKeyboard_ToggleShift();
                return;
            case 2:
                if (sWork_util_keyboard->x124 == 0) {
                    DWCUtilSound_PlaySe(9);
                    return;
                }
                break;
            case 3:
                if (sWork_util_keyboard->x123 == 0) {
                    DWCUtilSound_PlaySe(9);
                    return;
                }
                break;
            }
            if (sWork_util_keyboard->x11d == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            sWork_util_keyboard->x11c = kModKeyCodes_util_keyboard[sel - 0x2f];
            return;
        }
        sWork_util_keyboard->x11c = kButtonCodes_util_keyboard[sel - 0x33];
    }
    if (DWCUtilInput_IsKeyRepeated(2)) {
        if (sWork_util_keyboard->x123 == 0) {
            if (sWork_util_keyboard->x125 == 0) {
                DWCUtilSound_PlaySe(9);
                sWork_util_keyboard->x125 = 1;
            }
            return;
        }
        sWork_util_keyboard->x11c = 0x80;
    } else if (DWCUtilInput_IsKeyReleased(2)) {
        sWork_util_keyboard->x125 = 0;
    }
    if (DWCUtilInput_IsKeyPressed(0x400)) {
        DWCUtilKeyboard_ToggleCapsLock();
    }
    if (DWCUtilInput_IsKeyPressed(0x800)) {
        DWCUtilKeyboard_ToggleShift();
    }
}
#pragma thumb reset
