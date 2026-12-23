#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x11e];
    s8 x11e;
    u8 pad11f[4];
    u8 x123;
    u8 x124;
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d124;

extern UnkStruct_0212027c *sWork_util_keyboard;
extern u8 kDWCUtilScreenRect[];
extern UnkPos_0207d124 kKeyPositions_util_keyboard[];
extern u8 kKeySize_util_keyboard[];
extern UnkPos_0207d124 kModKeyPositions_util_keyboard[];
extern UnkPos_0207d124 kModKeySizes_util_keyboard[];
extern s32 kModKeySounds_util_keyboard[];
extern UnkPos_0207d124 kButtonPositions_util_keyboard[];
extern u8 kButtonSize_util_keyboard[];

void DWCUtilRect_SetPosSize(void *pos, void *size, s16 *rect);
BOOL DWCUtilInput_IsTouchPressed(void *rect);
void DWCUtilSound_PlaySe(s32 se);

void DWCUtilKeyboard_UpdateTouchStart(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        return;
    }
    sWork_util_keyboard->x11e = -1;
    for (i = 0; i < 0x2f; i++) {
        DWCUtilRect_SetPosSize(&kKeyPositions_util_keyboard[i], kKeySize_util_keyboard, rect);
        if (DWCUtilInput_IsTouchPressed(rect)) {
            if (sWork_util_keyboard->x124 == 0) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(0);
            sWork_util_keyboard->x11e = i;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        DWCUtilRect_SetPosSize(&kModKeyPositions_util_keyboard[i], &kModKeySizes_util_keyboard[i], rect);
        if (DWCUtilInput_IsTouchPressed(rect)) {
            if ((i == 3 && sWork_util_keyboard->x123 == 0) || (i == 2 && sWork_util_keyboard->x124 == 0)) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(kModKeySounds_util_keyboard[i]);
            sWork_util_keyboard->x11e = i + 0x2f;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize(&kButtonPositions_util_keyboard[i], kButtonSize_util_keyboard, rect);
        if (DWCUtilInput_IsTouchPressed(rect)) {
            DWCUtilSound_PlaySe(0);
            sWork_util_keyboard->x11e = i + 0x33;
            return;
        }
    }
}

#pragma thumb reset
