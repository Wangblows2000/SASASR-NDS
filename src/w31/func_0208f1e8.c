#include <nitro/types.h>

#pragma thumb on

BOOL func_02075744(void);
s32 func_0208f450(void);
BOOL func_0208f3e8(s32);
void func_0208f458(void);
void func_02075758(s32, s32);
extern s32 data_02120414;

s32 func_0208f1e8(void) {
    s32 *st = &data_02120414;
    if (func_02075744()) {
        return 1;
    }
    if (*st == 5) {
        return 0xf;
    }
    if (*st != 2 && *st != 3) {
        return 0xe;
    }
    switch (func_0208f450()) {
    case 1:
        *st = 6;
        break;
    case 0:
        *st = 6;
        break;
    case 2:
    case 3:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (func_0208f3e8(30000)) {
            func_0208f458();
            *st = 5;
            func_02075758(7, 0xfffe80ea);
            return 0xf;
        }
        break;
    case 8:
        *st = 4;
        break;
    }
    return 0;
}

#pragma thumb reset
