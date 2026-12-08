#include <nitro/types.h>

#pragma thumb on

u8 func_0206f250(void);
void func_0206f11c(void);
BOOL func_0206e7d8(u8 *state);
void func_0206f208(u32 st);

BOOL func_0206ef70(void) {
    u8 st = func_0206f250();
    u8 cur = *(volatile u8 *)&st;
    if (cur == 0 || cur == 0x12) {
        func_0206f11c();
        return TRUE;
    }
    func_0206e7d8(&st);
    func_0206f208(st);
    return FALSE;
}

#pragma thumb reset
