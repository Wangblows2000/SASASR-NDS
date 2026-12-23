#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x11c];
    u8 x11c;
    u8 pad11d;
    s8 x11e;
    u8 pad11f[3];
    u8 x122;
    u8 x123;
    u8 x124;
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d480;

extern UnkStruct_0212027c *sWork_util_keyboard;
extern u8 kDWCUtilScreenRect[];
extern UnkPos_0207d480 kKeyPositions_util_keyboard[];
extern u8 kKeySize_util_keyboard[];
extern UnkPos_0207d480 kModKeyPositions_util_keyboard[];
extern UnkPos_0207d480 kModKeySizes_util_keyboard[];
extern UnkPos_0207d480 kButtonPositions_util_keyboard[];
extern u8 kButtonSize_util_keyboard[];

void DWCUtilRect_SetPosSize(void *pos, void *size, s16 *rect);
BOOL DWCUtilInput_IsTouchHeld(void *rect);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilKeyboard_SetHighlightedKey(s32 sel);

void DWCUtilKeyboard_UpdateTouchHold(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchHeld(kDWCUtilScreenRect)) {
        goto fail;
    }
    for (i = 0; i < 0x2f; i++) {
        DWCUtilRect_SetPosSize(&kKeyPositions_util_keyboard[i], kKeySize_util_keyboard, rect);
        if (DWCUtilInput_IsTouchHeld(rect)) {
            if (sWork_util_keyboard->x11e != i) {
                goto fail;
            }
            DWCUtilKeyboard_SetHighlightedKey(i);
            goto clear;
        }
    }
    for (i = 2; i < 4; i++) {
        DWCUtilRect_SetPosSize(&kModKeyPositions_util_keyboard[i], &kModKeySizes_util_keyboard[i], rect);
        if (DWCUtilInput_IsTouchHeld(rect)) {
            if (sWork_util_keyboard->x11e != i + 0x2f) {
                goto fail;
            }
            DWCUtilKeyboard_SetHighlightedKey(i + 0x2f);
            if (i == 3) {
                sWork_util_keyboard->x122++;
                if (sWork_util_keyboard->x122 >= 0x28) {
                    if (sWork_util_keyboard->x123 == 0) {
                        DWCUtilSound_PlaySe(9);
                        sWork_util_keyboard->x11e = -1;
                        return;
                    }
                    sWork_util_keyboard->x11c = 0x80;
                    sWork_util_keyboard->x122 -= 7;
                }
            }
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kButtonPositions_util_keyboard[i], kButtonSize_util_keyboard, rect);
        if (DWCUtilInput_IsTouchHeld(rect)) {
            if (sWork_util_keyboard->x11e != i + 0x33) {
                goto fail;
            }
            DWCUtilKeyboard_SetHighlightedKey(i + 0x33);
            goto clear;
        }
    }
fail:
    DWCUtilKeyboard_SetHighlightedKey(-1);
clear:
    sWork_util_keyboard->x122 = 0;
}

#pragma thumb reset
