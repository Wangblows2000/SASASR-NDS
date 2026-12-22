#include <nitro/types.h>

#pragma thumb on

void func_0208e858(s32 mode, u8 *cfg);

void func_0208f43c(BOOL v, u8 *cfg) {
    s32 mode;
    switch (v) {
    default:
        mode = 0;
        break;
    case FALSE:
        mode = 1;
        break;
    }
    func_0208e858(mode, cfg);
}

#pragma thumb reset
