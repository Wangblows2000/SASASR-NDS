#include <w192/msl.h>

u32 __fread(void *ptr, u32 size, u32 n, W192File *f);

#pragma thumb on
u32 fread(void *ptr, u32 size, u32 n, W192File *f) {
    int idx;
    u32 ret;

    idx = 2;
    if (f != &__files[0]) {
        idx = 5;
    }
    W192_Begin(idx);
    ret = __fread(ptr, size, n, f);
    W192_End(idx);
    return ret;
}
#pragma thumb reset
