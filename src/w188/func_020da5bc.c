#include <nitro/types.h>

typedef void (*PmCb_w188)(s32, void *, void *, u32);
s32 func_020da5a0(PmCb_w188 cb, void *arg);
void func_020da268(s32 result, void *arg, void *st, u32 x);
void func_020da214(void);
extern u32 data_02113d0c;

#pragma thumb on
s32 func_020da5bc(void) {
    s32 result;
    s32 r = func_020da5a0(func_020da268, &result);
    if (r != 0) {
        return r;
    }
    data_02113d0c = 0xc;
    func_020da214();
    data_02113d0c = 2;
    return result;
}
#pragma thumb reset
