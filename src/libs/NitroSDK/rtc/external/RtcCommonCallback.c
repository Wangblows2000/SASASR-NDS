#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 lock;                       /* 0x04 */
    void (*cb)(u32 result, void *arg); /* 0x08 */
    u32 *buf;                       /* 0x0c */
    u32 *buf2;                      /* 0x10 */
    void *arg;                      /* 0x14 */
    u32 command;                    /* 0x18 */
    u32 seq;                        /* 0x1c */
    void (*intr)(void);             /* 0x20 */
} UnkRtcWork_020d8b88;

typedef struct {
    u32 year : 8;
    u32 month : 5;
    u32 : 3;
    u32 day : 6;
    u32 : 10;
} UnkRawDate_020d8b88;

typedef struct {
    u32 hour : 6;
    u32 : 2;
    u32 minute : 7;
    u32 : 1;
    u32 second : 7;
    u32 : 9;
} UnkRawTime_020d8b88;

typedef struct {
    u32 week : 3;
    u32 : 4;
    u32 we : 1;
    u32 hour : 6;
    u32 : 1;
    u32 he : 1;
    u32 minute : 7;
    u32 me : 1;
    u32 : 8;
} UnkRawAlarm_020d8b88;

typedef struct {
    u16 intr1 : 4;
    u16 : 2;
    u16 intr2 : 1;
    u16 : 9;
} UnkRawStat_020d8b88;

typedef struct {
    UnkRawDate_020d8b88 date;
    UnkRawTime_020d8b88 time;
} UnkRawDateTime_020d8b88;

extern UnkRtcWork_020d8b88 sInitialized_rtc_external;

u32 RtcBCD2HEX(u32 bcd);
u32 RTC_GetDayOfWeek(u32 *date);
BOOL RTCi_WriteRawStatus2Async(void);

#define RAW_DATETIME ((UnkRawDateTime_020d8b88 *)0x02fffde8)
#define RAW_TIME ((UnkRawTime_020d8b88 *)0x02fffdec)
#define RAW_ALARM ((UnkRawAlarm_020d8b88 *)0x02fffdec)
#define RAW_STAT ((UnkRawStat_020d8b88 *)0x02fffdea)

void RtcCommonCallback(u32 tag, u32 data, BOOL err) {
    UnkRtcWork_020d8b88 *w = &sInitialized_rtc_external;
    u32 ret;
    u8 command;
    u8 result;

    if (err) {
        if (w->seq != 0) {
            w->seq = 0;
        }
        if (w->lock != 0) {
            w->lock = 0;
        }
        if (w->cb != NULL) {
            void (*cb)(u32, void *) = w->cb;
            w->cb = NULL;
            cb(6, w->arg);
        }
        return;
    }
    command = (u8)((data & 0x7f00) >> 8);
    result = (u8)data;
    if (command == 0x30) {
        if (w->intr != NULL) {
            w->intr();
        }
        return;
    }
    if (result == 0) {
        ret = 0;
        switch (w->command) {
        case 0: {
            u32 *d = w->buf;
            UnkRawDateTime_020d8b88 *raw = RAW_DATETIME;
            d[0] = RtcBCD2HEX(raw->date.year);
            d[1] = RtcBCD2HEX(raw->date.month);
            d[2] = RtcBCD2HEX(raw->date.day);
            d[3] = RTC_GetDayOfWeek(d);
            break;
        }
        case 1: {
            u32 *t = w->buf;
            UnkRawTime_020d8b88 *raw = RAW_TIME;
            t[0] = RtcBCD2HEX(raw->hour);
            t[1] = RtcBCD2HEX(raw->minute);
            t[2] = RtcBCD2HEX(raw->second);
            break;
        }
        case 2: {
            u32 *d = w->buf;
            u32 *t;
            UnkRawDateTime_020d8b88 *raw = RAW_DATETIME;
            d[0] = RtcBCD2HEX(raw->date.year);
            d[1] = RtcBCD2HEX(raw->date.month);
            d[2] = RtcBCD2HEX(raw->date.day);
            d[3] = RTC_GetDayOfWeek(d);
            t = w->buf2;
            t[0] = RtcBCD2HEX(raw->time.hour);
            t[1] = RtcBCD2HEX(raw->time.minute);
            t[2] = RtcBCD2HEX(raw->time.second);
            break;
        }
        case 3:
        case 4:
        case 5:
            break;
        case 6:
            {
                u32 *p = w->buf;
                if (RAW_STAT->intr1 == 4) {
                    *p = 1;
                } else {
                    *p = 0;
                }
            }
            break;
        case 7:
            {
                u32 *p = w->buf;
                if (RAW_STAT->intr2) {
                    *p = 1;
                } else {
                    *p = 0;
                }
            }
            break;
        case 8: {
            u32 *a = w->buf;
            UnkRawAlarm_020d8b88 *raw = RAW_ALARM;
            a[0] = raw->week;
            a[1] = RtcBCD2HEX(raw->hour);
            a[2] = RtcBCD2HEX(raw->minute);
            a[3] = 0;
            if (raw->we) {
                a[3] += 1;
            }
            if (RAW_ALARM->he) {
                a[3] += 2;
            }
            if (((UnkRawAlarm_020d8b88 *)0x02fffdec)->me) {
                a[3] += 4;
            }
            break;
        }
        case 9:
            if (w->seq == 0) {
                if (*w->buf == 1) {
                    if (RAW_STAT->intr1 != 4) {
                        w->seq++;
                        RAW_STAT->intr1 = 4;
                        if (!RTCi_WriteRawStatus2Async()) {
                            w->seq = 0;
                            ret = 3;
                        }
                    }
                } else {
                    if (RAW_STAT->intr1 != 0) {
                        w->seq++;
                        RAW_STAT->intr1 = 0;
                        if (!RTCi_WriteRawStatus2Async()) {
                            w->seq = 0;
                            ret = 3;
                        }
                    }
                }
            } else {
                w->seq = 0;
            }
            break;
        case 10:
            if (w->seq == 0) {
                if (*w->buf == 1) {
                    if (!RAW_STAT->intr2) {
                        w->seq++;
                        RAW_STAT->intr2 = 1;
                        if (!RTCi_WriteRawStatus2Async()) {
                            w->seq = 0;
                            ret = 3;
                        }
                    }
                } else {
                    if (RAW_STAT->intr2 != 0) {
                        w->seq++;
                        RAW_STAT->intr2 = 0;
                        if (!RTCi_WriteRawStatus2Async()) {
                            w->seq = 0;
                            ret = 3;
                        }
                    }
                }
            } else {
                w->seq = 0;
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            ret = 4;
            w->seq = 0;
            break;
        }
    } else {
        w->seq = 0;
        switch (result) {
        case 1:
            ret = 4;
            break;
        case 2:
            ret = 5;
            break;
        case 3:
            ret = 1;
            break;
        case 0:
        case 4:
        default:
            ret = 6;
            break;
        }
    }
    if (w->seq == 0) {
        if (w->lock != 0) {
            w->lock = 0;
        }
        if (w->cb != NULL) {
            void (*cb)(u32, void *) = w->cb;
            w->cb = NULL;
            cb(ret, w->arg);
        }
    }
}

#pragma thumb reset
