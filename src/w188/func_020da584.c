#include <nitro/types.h>

typedef void (*PmCb_w188)(s32, void *, void *, u32);
s32 func_020da528(u32 a, u32 b, PmCb_w188 cb, void *arg);
void func_020da268(s32 result, void *arg, void *st, u32 x);
void func_020da214(void);

#pragma thumb on
s32 func_020da584(u32 a, u32 b) {
    s32 result;
    s32 r = func_020da528(a, b, func_020da268, &result);
    if (r != 0) {
        return r;
    }
    func_020da214();
    return result;
}
#pragma thumb reset
