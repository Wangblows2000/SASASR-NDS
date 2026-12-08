#include <nitro/types.h>

#pragma thumb on

s32 func_0206e828(void);
void func_02072ed8(void);
void func_02072e60(void);
s32 func_0206e88c(void);

BOOL func_0206e7d8(u8 *state) {
    u8 s = *state;
    if (s <= 10) {
        s32 r = func_0206e828();
        if (r == 1) {
            *state = 0;
            return TRUE;
        }
        if (r == -1) {
            *state = 0x12;
            return TRUE;
        }
    } else if (s == 0xe) {
        func_02072ed8();
        func_02072e60();
        *state = 0xc;
    } else if (s < 0x12) {
        if (func_0206e88c() == 1) {
            *state = 10;
        }
    }
    return FALSE;
}

#pragma thumb reset
