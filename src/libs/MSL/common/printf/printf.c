#include <w192/msl.h>

extern W192File data_02113d64;
extern W192Mutex data_0212ca94;

s32 fwide(W192File *f, s32 mode);
s32 __pformatter(void *proc, void *arg, const char *fmt, char *ap, u32 unk);
void *__FileWrite(void *arg, const char *s, u32 n);

#pragma thumb on
s32 printf(const char *fmt, ...) {
    s32 ret;
    char *ap;

    if (fwide(&data_02113d64, -1) >= 0) {
        return -1;
    }
    if (!OS_TryLockMutex(&data_0212ca94)) {
        __cs_id[3] = W192_GetThread()->cur;
        __cs_ref[3] = 1;
    } else if (W192_GetThread()->cur == __cs_id[3]) {
        __cs_ref[3]++;
    } else {
        OS_LockMutex(&data_0212ca94);
        __cs_id[3] = W192_GetThread()->cur;
        __cs_ref[3] = 1;
    }
    ap = (char *)(((u32)&fmt & ~3) + 4);
    ret = __pformatter(__FileWrite, &data_02113d64, fmt, ap, 0);
    if (--__cs_ref[3] == 0) {
        OS_UnlockMutex(&data_0212ca94);
    }
    return ret;
}
#pragma thumb reset
