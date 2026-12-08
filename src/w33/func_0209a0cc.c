#include <nitro/types.h>

#pragma thumb on

BOOL func_02075744(u8 aid);
BOOL func_020918c4(u8 aid);
BOOL func_02091adc(u8 aid);
s32 func_0209a808(u8 aid);
s32 func_0209ad6c(u8 aid);
s32 func_0209a454(s32 type);
BOOL func_02099f8c(void);

BOOL func_0209a0cc(u8 aid, s32 type) {
    if (func_02075744(aid) || (type == 1 && !func_020918c4(aid))) {
        return FALSE;
    }
    if (!func_02091adc(aid)) {
        return FALSE;
    }
    if (func_0209a808(aid) == 1) {
        return FALSE;
    }
    if (func_0209ad6c(aid) < func_0209a454(type)) {
        return FALSE;
    }
    if (func_02099f8c()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
