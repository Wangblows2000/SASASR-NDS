#include <nitro/types.h>

typedef struct {
    u8 pad0[0x120];
    s8 x120;
    s8 x121;
} UnkStruct_0212027c;

extern UnkStruct_0212027c *sWork_util_keyboard;
extern s8 kNavigation_util_keyboard[][4];

void DWCUtilKeyboard_UpdateCursor(void);
void DWCUtilSound_PlaySe(s32 se);

#pragma thumb on
void DWCUtilKeyboard_MoveCursor(int dir)
{
    int old;
    int cur;

    old = sWork_util_keyboard->x121;
    sWork_util_keyboard->x121 = kNavigation_util_keyboard[old][dir];
    cur = sWork_util_keyboard->x121;
    if (cur == 0x2e && dir == 3) {
        sWork_util_keyboard->x120 = old;
    } else if (cur == 0x33 && (dir == 1 || dir == 3)) {
        sWork_util_keyboard->x120 = old;
    } else if (cur == 0x34 && (dir == 1 || dir == 3)) {
        if (old != 0x2e) {
            sWork_util_keyboard->x120 = old;
        }
    } else if (cur == -1) {
        if (sWork_util_keyboard->x120 == 0x23 || sWork_util_keyboard->x120 == 0x32) {
            sWork_util_keyboard->x121 = 0x23;
        } else {
            sWork_util_keyboard->x121 = 0x22;
        }
    } else if (cur == -2) {
        switch (sWork_util_keyboard->x120) {
        case 0:
        case 0x31:
            sWork_util_keyboard->x121 = 0x31;
            break;
        case 1:
        case 0x24:
            sWork_util_keyboard->x121 = 0x24;
            break;
        case 3:
        case 0x26:
            sWork_util_keyboard->x121 = 0x26;
            break;
        case 4:
        case 0x27:
            sWork_util_keyboard->x121 = 0x27;
            break;
        case 5:
        case 0x28:
            sWork_util_keyboard->x121 = 0x28;
            break;
        default:
            sWork_util_keyboard->x121 = 0x25;
            break;
        }
    } else if (cur == -3) {
        switch (sWork_util_keyboard->x120) {
        case 6:
        case 0x29:
            sWork_util_keyboard->x121 = 0x29;
            break;
        case 7:
        case 0x2a:
            sWork_util_keyboard->x121 = 0x2a;
            break;
        case 9:
        case 0x2c:
            sWork_util_keyboard->x121 = 0x2c;
            break;
        case 10:
        case 0x2d:
            sWork_util_keyboard->x121 = 0x2d;
            break;
        case 11:
        case 0x22:
        case 0x23:
        case 0x32:
            sWork_util_keyboard->x121 = 0x2e;
            break;
        default:
            sWork_util_keyboard->x121 = 0x2b;
            break;
        }
    } else if (cur == -4) {
        switch (sWork_util_keyboard->x120) {
        case 0:
        case 0x31:
            sWork_util_keyboard->x121 = 0;
            break;
        case 1:
        case 0x24:
            sWork_util_keyboard->x121 = 1;
            break;
        case 3:
        case 0x26:
            sWork_util_keyboard->x121 = 3;
            break;
        case 4:
        case 0x27:
            sWork_util_keyboard->x121 = 4;
            break;
        case 5:
        case 0x28:
            sWork_util_keyboard->x121 = 5;
            break;
        default:
            sWork_util_keyboard->x121 = 2;
            break;
        }
    } else if (cur == -5) {
        switch (sWork_util_keyboard->x120) {
        case 6:
        case 0x29:
            sWork_util_keyboard->x121 = 6;
            break;
        case 7:
        case 0x2a:
            sWork_util_keyboard->x121 = 7;
            break;
        case 9:
        case 0x2c:
            sWork_util_keyboard->x121 = 9;
            break;
        case 10:
        case 0x2d:
            sWork_util_keyboard->x121 = 10;
            break;
        case 11:
        case 0x22:
            sWork_util_keyboard->x121 = 11;
            break;
        case 0x23:
        case 0x32:
            sWork_util_keyboard->x121 = 0x32;
            break;
        default:
            sWork_util_keyboard->x121 = 8;
            break;
        }
    }
    DWCUtilKeyboard_UpdateCursor();
    DWCUtilSound_PlaySe(8);
}
#pragma thumb reset
