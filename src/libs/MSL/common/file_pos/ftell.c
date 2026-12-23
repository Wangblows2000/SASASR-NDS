#include <w192/msl.h>

extern W192File data_02113d64;
extern W192File data_02113db0;

u32 _ftell(W192File *f);

#pragma thumb on
u32 ftell(W192File *f) {
    u8 idx;
    u32 ret;

    if (f == &__files[0]) {
        idx = 2;
    } else if (f == &data_02113d64) {
        idx = 3;
    } else if (f == &data_02113db0) {
        idx = 4;
    } else {
        idx = 5;
    }
    W192_Begin(idx);
    ret = _ftell(f);
    W192_End(idx);
    return ret;
}
#pragma thumb reset
