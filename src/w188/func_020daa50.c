#include <nitro/types.h>

BOOL func_020ce354(void);
void func_020ce360(void);
BOOL func_020da90c(u32 mode, u32 sub, BOOL force, BOOL alt);

#pragma thumb on
BOOL func_020daa50(u32 mode) {
    if (mode != 1) {
        mode = 0;
        if (func_020ce354()) {
            func_020ce360();
        }
    }
    return func_020da90c(mode, 0, 0, 1);
}
#pragma thumb reset
