#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 year;
    u32 month;
    u32 day;
    u32 week;
} W60Date_020759e0;

typedef struct {
    u32 hour;
    u32 minute;
    u32 second;
} W60Time_020759e0;

typedef struct {
    s32 valid;   /* 0x00 */
    s64 now;     /* 0x04 */
    s64 diff;    /* 0x0c */
} W60Clock_020759e0;

extern char data_0210d44c[];
extern s32 errno;
extern const char *kMonthNames_dwc_datetime[];
extern W60Clock_020759e0 sServerTime_dwc_datetime;
u32 strlen(const char *s);
s32 RTC_GetDateTime(W60Date_020759e0 *d, W60Time_020759e0 *t);
s64 RTC_ConvertDateTimeToSecond(W60Date_020759e0 *d, W60Time_020759e0 *t);
char *strcpy(char *d, const char *s);
s32 atoi(const char *s);
s32 strcmp(const char *a, const char *b);

BOOL DWCi_SetServerDateTime(const char *s) {
    W60Date_020759e0 date;
    W60Time_020759e0 time;
    char buf[0x20];
    s64 now;
    s64 t;
    s32 i;

    if (strlen(s) != strlen(data_0210d44c) || s[7] != ' ' || s[11] != ' ' || s[16] != ' ' ||
        s[19] != ':' || s[22] != ':' || s[25] != ' ') {
        goto fail;
    }
    if (RTC_GetDateTime(&date, &time) != 0) {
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
    date.year = atoi(buf + 12);
    if (errno == 0x22) {
        goto fail;
    }
    date.year -= 2000;
    date.month = 13;
    for (i = 0; i < 12; i++) {
        if (strcmp(kMonthNames_dwc_datetime[i], buf + 8) == 0) {
            date.month = i + 1;
            break;
        }
    }
    if (date.month > 12) {
        goto fail;
    }
    errno = 0;
    date.day = atoi(buf + 5);
    if (errno == 0x22) {
        goto fail;
    }
    errno = 0;
    time.hour = atoi(buf + 17);
    if (errno == 0x22) {
        goto fail;
    }
    errno = 0;
    time.minute = atoi(buf + 20);
    if (errno == 0x22) {
        goto fail;
    }
    errno = 0;
    time.second = atoi(buf + 23);
    if (errno == 0x22) {
        goto fail;
    }
    t = RTC_ConvertDateTimeToSecond(&date, &time);
    if (t == -1) {
        goto fail;
    }
    sServerTime_dwc_datetime.diff = now - t;
    sServerTime_dwc_datetime.now = now;
    sServerTime_dwc_datetime.valid = 1;
    return TRUE;
fail:
    return FALSE;
}

#pragma thumb reset
