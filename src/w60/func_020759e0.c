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
extern s32 data_0212ce24;
extern const char *data_0210d41c[];
extern W60Clock_020759e0 data_0211dd60;
u32 func_020e378c(const char *s);
s32 func_020d8b64(W60Date_020759e0 *d, W60Time_020759e0 *t);
s64 func_020d8f7c(W60Date_020759e0 *d, W60Time_020759e0 *t);
char *func_020e37a0(char *d, const char *s);
s32 func_020e49ac(const char *s);
s32 func_020e3870(const char *a, const char *b);

BOOL func_020759e0(const char *s) {
    W60Date_020759e0 date;
    W60Time_020759e0 time;
    char buf[0x20];
    s64 now;
    s64 t;
    s32 i;

    if (func_020e378c(s) != func_020e378c(data_0210d44c) || s[7] != ' ' || s[11] != ' ' || s[16] != ' ' ||
        s[19] != ':' || s[22] != ':' || s[25] != ' ') {
        goto fail;
    }
    if (func_020d8b64(&date, &time) != 0) {
        goto fail;
    }
    now = func_020d8f7c(&date, &time);
    if (now == -1) {
        goto fail;
    }
    func_020e37a0(buf, s);
    buf[7] = 0;
    buf[11] = 0;
    buf[16] = 0;
    buf[19] = 0;
    buf[22] = 0;
    buf[25] = 0;
    data_0212ce24 = 0;
    date.year = func_020e49ac(buf + 12);
    if (data_0212ce24 == 0x22) {
        goto fail;
    }
    date.year -= 2000;
    date.month = 13;
    for (i = 0; i < 12; i++) {
        if (func_020e3870(data_0210d41c[i], buf + 8) == 0) {
            date.month = i + 1;
            break;
        }
    }
    if (date.month > 12) {
        goto fail;
    }
    data_0212ce24 = 0;
    date.day = func_020e49ac(buf + 5);
    if (data_0212ce24 == 0x22) {
        goto fail;
    }
    data_0212ce24 = 0;
    time.hour = func_020e49ac(buf + 17);
    if (data_0212ce24 == 0x22) {
        goto fail;
    }
    data_0212ce24 = 0;
    time.minute = func_020e49ac(buf + 20);
    if (data_0212ce24 == 0x22) {
        goto fail;
    }
    data_0212ce24 = 0;
    time.second = func_020e49ac(buf + 23);
    if (data_0212ce24 == 0x22) {
        goto fail;
    }
    t = func_020d8f7c(&date, &time);
    if (t == -1) {
        goto fail;
    }
    data_0211dd60.diff = now - t;
    data_0211dd60.now = now;
    data_0211dd60.valid = 1;
    return TRUE;
fail:
    return FALSE;
}

#pragma thumb reset
