#include <w192/msl.h>

u32 func_020e0930(void *ptr, u32 size, u32 n, W192File *f);

#pragma thumb on
u32 func_020e0884(void *ptr, u32 size, u32 n, W192File *f) {
    int idx;
    u32 ret;

    idx = 2;
    if (f != &data_02113d18[0]) {
        idx = 5;
    }
    W192_Begin(idx);
    ret = func_020e0930(ptr, size, n, f);
    W192_End(idx);
    return ret;
}
#pragma thumb reset
