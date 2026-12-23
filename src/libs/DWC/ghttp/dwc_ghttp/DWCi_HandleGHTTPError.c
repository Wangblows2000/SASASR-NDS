#include <nitro/types.h>

#pragma thumb on

void DWCi_SetError(s32 type, s32 code);

s32 DWCi_HandleGHTTPError(s32 err) {
    s32 code = -98000;
    s32 type = 7;

    if (err == 0) {
        return 0;
    }
    switch (err) {
    case -7:
        code -= 800;
        break;
    case -6:
        code -= 810;
        break;
    case -5:
        code -= 840;
        break;
    case -4:
    case -3:
    case -2:
        code -= 820;
        break;
    case -1:
        code -= 830;
        break;
    case 1:
    case 19:
        type = 9;
        code -= 1;
        break;
    case 2:
        code -= 840;
        break;
    case 3:
        code -= 850;
        break;
    case 4:
        code -= 30;
        break;
    case 5:
        code -= 50;
        break;
    case 6:
    case 11:
    case 12:
        code -= 20;
        break;
    case 7:
        code -= 860;
        break;
    case 8:
    case 9:
    case 10:
        code -= 870;
        break;
    case 13:
    case 14:
        code -= 880;
        break;
    case 15:
        code -= 890;
        break;
    case 16:
        code -= 900;
        break;
    case 17:
        code -= 910;
        break;
    }
    DWCi_SetError(type, code);
    return err;
}

#pragma thumb reset
