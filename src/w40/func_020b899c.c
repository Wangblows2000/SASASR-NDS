#include <nitro/types.h>

extern void *data_02121c44;
void *func_020b895c(void *head, s32 s);

#pragma thumb on

BOOL func_020b899c(s32 s) {
    if (s <= 0 || func_020b895c(&data_02121c44, s) == NULL) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
