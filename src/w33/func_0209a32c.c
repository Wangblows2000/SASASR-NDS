#include <nitro/types.h>

#pragma thumb on

BOOL func_02075744(u8 aid);
void *func_02091a04(u8 aid);
u8 func_02091814(void);
s32 func_020ad734(void *p);
void func_020ad6ec(void *p);

BOOL func_0209a32c(u8 aid) {
    void *p;
    if (func_02075744(aid)) {
        return FALSE;
    }
    p = func_02091a04(aid);
    if (aid == func_02091814() || p == NULL || func_020ad734(p) != 1) {
        return FALSE;
    }
    func_020ad6ec(p);
    return TRUE;
}

#pragma thumb reset
