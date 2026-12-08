#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

void func_020de6e8(volatile u16 *p);
s32 func_020deba4(void (*cb)(void *));
s32 func_020debc8(void (*cb)(void *));
void func_020887cc(void *msg);

BOOL func_02088730(void) {
    data_02120360->f1e5c = 1;
    func_020de6e8(&data_02120360->f168c);
    if (data_02120360->f168c != 2) {
        if (func_020deba4(func_020887cc) != 2) {
            return FALSE;
        }
        do {
            func_020de6e8(&data_02120360->f168c);
        } while (data_02120360->f168c != 2);
    }
    if (func_020debc8(func_020887cc) != 2) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
