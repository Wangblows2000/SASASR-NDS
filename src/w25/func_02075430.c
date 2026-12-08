#include <nitro/types.h>

#pragma thumb on

s32 func_02074d9c(void *p);
s32 func_02074d60(void *p);
u64 func_02074d34(void *p);
s32 func_02074d4c(void *p);
u64 func_02074d50(void *p);

BOOL func_02075430(void *a, void *b) {
    s32 t = func_02074d9c(a);
    if (t != func_02074d9c(b)) {
        return FALSE;
    }
    if (t == 3) {
        if (func_02074d60(a) == func_02074d60(b)) {
            return TRUE;
        }
        return FALSE;
    }
    if (t == 1) {
        if (func_02074d34(a) == func_02074d34(b) && func_02074d4c(a) == func_02074d4c(b)) {
            return TRUE;
        }
        return FALSE;
    }
    if (t == 2) {
        if (func_02074d50(a) == func_02074d50(b)) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
