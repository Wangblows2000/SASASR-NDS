#include <nitro/types.h>

#pragma thumb on

extern char data_0211090c[];
void gpiSetErrorString(void *p, const char *msg);
BOOL gpiIsValidDate(s32 day, s32 month, s32 year);

s32 gpiIntToDate(void *p, s32 date, s32 *day, s32 *month, s32 *year) {
    s32 d = (date >> 24) & 0xff;
    s32 m = (date >> 16) & 0xff;
    s32 y = date & 0xffff;
    if (!gpiIsValidDate(d, m, y)) {
        gpiSetErrorString(p, data_0211090c);
        return 2;
    }
    *day = d;
    *month = m;
    *year = y;
    return 0;
}

#pragma thumb reset
