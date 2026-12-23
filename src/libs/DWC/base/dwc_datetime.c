#include <nitro/types.h>
#include "libs/DWC/base/dwc_datetime.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/rtc/convert.h"
#include "libs/NitroSDK/rtc/external.h"

typedef struct W60Time_020759e0 W60Time_020759e0;

struct W60Time_020759e0 {
    u32 hour;
    u32 minute;
    u32 second;
};

#pragma thumb on

BOOL DWCi_SetServerDateTime(const char *s) {
    AossRc4 date;
    W60Time_020759e0 time;
    char buf[0x20];
    s64 now;
    s64 t;
    s32 i;

    if (strlen(s) != strlen(data_0210d44c) || s[7] != ' ' || s[11] != ' ' || s[16] != ' ' ||
        s[19] != ':' || s[22] != ':' || s[25] != ' ') {
        goto fail;
    }
    if (RTC_GetDateTime((u32)&date, (u32)&time) != 0) {
        goto fail;
    }
    now = RTC_ConvertDateTimeToSecond(&date, &time);
    if (now == -1) {
        goto fail;
    }
    strcpy(buf, s);
    buf[7] = 0;
    buf[11] = 0;
    buf[16] = 0;
    buf[19] = 0;
    buf[22] = 0;
    buf[25] = 0;
    errno = 0;
    date.i = ((s32 (*)(const char *))atoi)(buf + 12);
    if (errno == 0x22) {
        goto fail;
    }
    date.i -= 2000;
    date.j = 13;
    for (i = 0; i < 12; i++) {
        if (strcmp(kMonthNames_dwc_datetime[i], buf + 8) == 0) {
            date.j = i + 1;
            break;
        }
    }
    if (date.j > 12) {
        goto fail;
    }
    errno = 0;
    date.state = (u8 *)((s32 (*)(const char *))atoi)(buf + 5);
    if (errno == 0x22) {
        goto fail;
    }
    errno = 0;
    time.hour = ((s32 (*)(const char *))atoi)(buf + 17);
    if (errno == 0x22) {
        goto fail;
    }
    errno = 0;
    time.minute = ((s32 (*)(const char *))atoi)(buf + 20);
    if (errno == 0x22) {
        goto fail;
    }
    errno = 0;
    time.second = ((s32 (*)(const char *))atoi)(buf + 23);
    if (errno == 0x22) {
        goto fail;
    }
    t = RTC_ConvertDateTimeToSecond(&date, &time);
    if (t == -1) {
        goto fail;
    }
    sServerTime_dwc_datetime.offset = now - t;
    sServerTime_dwc_datetime.localTime = now;
    sServerTime_dwc_datetime.isValid = 1;
    return TRUE;
fail:
    return FALSE;
}

#pragma thumb reset
