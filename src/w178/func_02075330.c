#include <nitro/types.h>

s32 func_02074d9c(void *p);
u64 func_02074d50(const void *p);

#pragma thumb on
u64 func_02075330(void *o) {
    if (func_02074d9c(o) == 2) {
        return func_02074d50(o);
    }
    return 0;
}
#pragma thumb reset
