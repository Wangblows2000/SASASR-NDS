#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 x0;
    u32 *x4;
    u8 x8[0x21];
    u8 x29;
    u8 x2a;
} UnkStruct_02120300;

extern UnkStruct_02120300 *sWork_util_edit_text;

s32 DWCUtilKeyboard_GetPressedChar(void);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilKeyboard_SetEraseEnabled(s32 a);
void DWCUtilKeyboard_SetTypeEnabled(s32 a);
void DWCUtil_SetState(void (*fn)(void));
BOOL DWCUtilEditText_IsTextValid(void);
void DWCUtilEditText_DrawText(void);
void DWCUtilEditText_SetCursorPosition(void);
void DWCUtilEditText_BeginClose(void);

void DWCUtilEditText_HandleKey(void) {
    s32 c = DWCUtilKeyboard_GetPressedChar();

    switch (c) {
    case 0x80:
        if (sWork_util_edit_text->x29 != 0) {
            DWCUtilSound_PlaySe(3);
            sWork_util_edit_text->x29--;
            sWork_util_edit_text->x8[sWork_util_edit_text->x29] = 0;
            if (sWork_util_edit_text->x29 == 0) {
                DWCUtilKeyboard_SetEraseEnabled(0);
            }
            DWCUtilKeyboard_SetTypeEnabled(1);
        }
        break;
    case 0x82:
        DWCUtilSound_PlaySe(7);
        sWork_util_edit_text->x2a = 0;
        DWCUtil_SetState(DWCUtilEditText_BeginClose);
        return;
    case 0x83:
        if (DWCUtilEditText_IsTextValid()) {
            DWCUtilSound_PlaySe(6);
            sWork_util_edit_text->x2a = 1;
        } else {
            sWork_util_edit_text->x2a = 2;
            DWCUtilSound_PlaySe(9);
        }
        *sWork_util_edit_text->x4 = (*sWork_util_edit_text->x4 & 0xc1fffcff) | 0x200;
        DWCUtil_SetState(DWCUtilEditText_BeginClose);
        return;
    case 0:
        break;
    case 0xe01d:
    default:
        if (sWork_util_edit_text->x29 != 0x20) {
            DWCUtilSound_PlaySe(1);
            sWork_util_edit_text->x8[sWork_util_edit_text->x29] = c;
            sWork_util_edit_text->x29++;
            DWCUtilKeyboard_SetEraseEnabled(1);
            if (sWork_util_edit_text->x29 == 0x20) {
                DWCUtilKeyboard_SetTypeEnabled(0);
            }
        }
        break;
    }
    DWCUtilEditText_DrawText();
    DWCUtilEditText_SetCursorPosition();
}

#pragma thumb reset
