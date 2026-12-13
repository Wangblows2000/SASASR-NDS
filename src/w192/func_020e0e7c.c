#include <w192/msl.h>

extern W192File data_02113d64;
extern W192File data_02113db0;

u32 func_020e0e34(W192File *f);

#pragma thumb on
u32 func_020e0e7c(W192File *f) {
    u8 idx;
    u32 ret;

    if (f == &data_02113d18[0]) {
        idx = 2;
    } else if (f == &data_02113d64) {
        idx = 3;
    } else if (f == &data_02113db0) {
        idx = 4;
    } else {
        idx = 5;
    }
    W192_Begin(idx);
    ret = func_020e0e34(f);
    W192_End(idx);
    return ret;
}
#pragma thumb reset
