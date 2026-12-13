#include <nitro/types.h>

s32 func_020d8f04(void *date);
s32 func_020d8f64(void *time);

#pragma thumb on
s64 func_020d8f7c(void *date, void *time) {
    s32 days = func_020d8f04(date);
    s32 secs;
    if (days == -1) {
        return -1;
    }
    secs = func_020d8f64(time);
    if (secs == -1) {
        return -1;
    }
    return (s64)((s64)days * 86400ULL) + secs;
}
#pragma thumb reset
