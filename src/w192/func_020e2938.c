#include <w192/msl.h>

extern W192File data_02113d64;
extern W192Mutex data_0212ca94;

s32 func_020e49b8(W192File *f, s32 mode);
s32 func_020e2334(void *proc, void *arg, const char *fmt, char *ap, u32 unk);
void *func_020e28f4(void *arg, const char *s, u32 n);

#pragma thumb on
s32 func_020e2938(const char *fmt, ...) {
    s32 ret;
    char *ap;

    if (func_020e49b8(&data_02113d64, -1) >= 0) {
        return -1;
    }
    if (!func_020d7340(&data_0212ca94)) {
        data_0212ca04[3] = W192_GetThread()->cur;
        data_0212ca28[3] = 1;
    } else if (W192_GetThread()->cur == data_0212ca04[3]) {
        data_0212ca28[3]++;
    } else {
        func_020d72bc(&data_0212ca94);
        data_0212ca04[3] = W192_GetThread()->cur;
        data_0212ca28[3] = 1;
    }
    ap = (char *)(((u32)&fmt & ~3) + 4);
    ret = func_020e2334(func_020e28f4, &data_02113d64, fmt, ap, 0);
    if (--data_0212ca28[3] == 0) {
        func_020d72f8(&data_0212ca94);
    }
    return ret;
}
#pragma thumb reset
