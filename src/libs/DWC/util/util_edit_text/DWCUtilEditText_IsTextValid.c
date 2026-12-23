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

void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
s32 DWCUtilString_GetLength(const u8 *s, s32 max);

BOOL DWCUtilEditText_IsTextValid(void) {
    s32 a;
    s32 b;
    s32 len;
    s32 i;
    u8 c;

    DWCUtil_GetSceneArgs(&a, &b);
    if (b == 1) {
        DWCUtil_DrawTopMessage(0x35, -1, 0);
    }
    DWCUtil_GetSceneArgs(&a, &b);
    if (a == 0) {
        if (sWork_util_edit_text->x8[0] != 0) {
            return TRUE;
        }
        return FALSE;
    }
    if (b == 1 && sWork_util_edit_text->x8[0] == 0) {
        return FALSE;
    }
    len = DWCUtilString_GetLength(sWork_util_edit_text->x8, 0x20);
    switch (len) {
    case 0:
    case 5:
    case 13:
    case 16:
        return TRUE;
    case 10:
    case 26:
    case 32:
        for (i = 0; i < len; i++) {
            c = sWork_util_edit_text->x8[i];
            if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
                continue;
            }
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
