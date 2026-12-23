#include <nitro/types.h>

#pragma thumb on

extern char data_0211090c[];
void func_020abe88(void *p, const char *msg);
BOOL func_020a713c(s32 day, s32 month, s32 year);

s32 func_020a7218(void *p, s32 date, s32 *day, s32 *month, s32 *year) {
    s32 d = (date >> 24) & 0xff;
    s32 m = (date >> 16) & 0xff;
    s32 y = date & 0xffff;
    if (!func_020a713c(d, m, y)) {
        func_020abe88(p, data_0211090c);
        return 2;
    }
    *day = d;
    *month = m;
    *year = y;
    return 0;
}

#pragma thumb reset
