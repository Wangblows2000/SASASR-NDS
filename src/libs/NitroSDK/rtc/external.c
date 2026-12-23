#include <nitro/types.h>
#include "libs/NitroSDK/rtc/external.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/pxi/pxi_init.h"
#include "libs/NitroSDK/rtc/convert.h"
#include "libs/NitroSDK/rtc/internal.h"

typedef struct UnkRawDateTime_020d8b88 UnkRawDateTime_020d8b88;
typedef struct UnkRtcWork_020d8b88 UnkRtcWork_020d8b88;
typedef struct UnkStruct_02129b20 UnkStruct_02129b20;
typedef struct W187Rtc W187Rtc;

struct UnkStruct_02129b20 {
    u16 init;
    u16 pad2;
    u32 busy;
    u32 x8;
    u32 xc;
    u32 x10;
    u32 x14;
    u32 x18;
    u32 x1c;
    u32 x20;
};

struct W187Rtc {
    u16 init;
    u16 pad2;
    u32 busy;   /* 0x04 */
    u32 x8;     /* 0x08 callback */
    u32 xc;     /* 0x0c */
    u32 x10;    /* 0x10 */
    u32 x14;    /* 0x14 */
    u32 x18;    /* 0x18 command */
    u32 x1c;    /* 0x1c */
    u32 x20;    /* 0x20 */
    u32 x24;    /* 0x24 result */
};

struct UnkRtcWork_020d8b88 {
    u32 f0;
    u32 lock;                       /* 0x04 */
    void (*cb)(u32 result, void *arg); /* 0x08 */
    u32 *buf;                       /* 0x0c */
    u32 *buf2;                      /* 0x10 */
    void *arg;                      /* 0x14 */
    u32 command;                    /* 0x18 */
    u32 seq;                        /* 0x1c */
    void (*intr)(void);             /* 0x20 */
};

struct UnkRawDateTime_020d8b88 {
    RTCRawDate date;
    RTCRawTime time;
};

#pragma thumb on
void RTC_Init(void) {
    if ((*(UnkStruct_02129b20 *)sInitialized_rtc_external).init == 0) {
        (*(UnkStruct_02129b20 *)sInitialized_rtc_external).init = 1;
        (*(UnkStruct_02129b20 *)sInitialized_rtc_external).busy = 0;
        (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x8 = 0;
        (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x20 = 0;
        (*(UnkStruct_02129b20 *)sInitialized_rtc_external).xc = 0;
        (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x10 = 0;
        PXI_Init();
        while (!PXI_IsCallbackReady(5, 1)) {
        }
        PXI_SetFifoRecvCallback(5, RtcCommonCallback);
    }
}

s32 RTC_GetDateAsync(u32 a, u32 b, u32 c) {
    u32 e = OS_DisableInterrupts();
    if ((*(UnkStruct_02129b20 *)sInitialized_rtc_external).busy) {
        OS_RestoreInterrupts(e);
        return 1;
    }
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).busy = 1;
    OS_RestoreInterrupts(e);
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x18 = 0;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x1c = 0;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).xc = a;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x8 = b;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x14 = c;
    if (((BOOL (*)(void))RTCi_ReadRawDateAsync)()) {
        return 0;
    }
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).busy = 0;
    return 3;
}

s32 RTC_GetDate(s32 p0) {
    s32 t0 = RTC_GetDateAsync(p0, (u32)RtcGetResultCallback, 0);
    *(u32 *)((u8 *)sInitialized_rtc_external + 0x24) = t0;
    if (t0 == 0) {
        ((s32 (*)())RtcWaitBusy)(t0, sInitialized_rtc_external);
    }
    return *(u32 *)((u8 *)sInitialized_rtc_external + 0x24);
}

s32 RTC_GetTimeAsync(u32 a, u32 b, u32 c) {
    u32 e = OS_DisableInterrupts();
    if ((*(UnkStruct_02129b20 *)sInitialized_rtc_external).busy) {
        OS_RestoreInterrupts(e);
        return 1;
    }
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).busy = 1;
    OS_RestoreInterrupts(e);
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x18 = 1;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x1c = 0;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).xc = a;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x8 = b;
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).x14 = c;
    if (((BOOL (*)(void))RTCi_ReadRawTimeAsync)()) {
        return 0;
    }
    (*(UnkStruct_02129b20 *)sInitialized_rtc_external).busy = 0;
    return 3;
}

s32 RTC_GetTime(s32 p0) {
    s32 t0 = RTC_GetTimeAsync(p0, (u32)RtcGetResultCallback, 0);
    *(u32 *)((u8 *)sInitialized_rtc_external + 0x24) = t0;
    if (t0 == 0) {
        ((s32 (*)())RtcWaitBusy)(t0, sInitialized_rtc_external);
    }
    return *(u32 *)((u8 *)sInitialized_rtc_external + 0x24);
}

s32 RTC_GetDateTimeAsync(u32 a, u32 b, u32 c, u32 d) {
    u32 e = OS_DisableInterrupts();
    if ((*(W187Rtc *)sInitialized_rtc_external).busy) {
        OS_RestoreInterrupts(e);
        return 1;
    }
    (*(W187Rtc *)sInitialized_rtc_external).busy = 1;
    OS_RestoreInterrupts(e);
    (*(W187Rtc *)sInitialized_rtc_external).x18 = 2;
    (*(W187Rtc *)sInitialized_rtc_external).x1c = 0;
    (*(W187Rtc *)sInitialized_rtc_external).xc = a;
    (*(W187Rtc *)sInitialized_rtc_external).x10 = b;
    (*(W187Rtc *)sInitialized_rtc_external).x8 = c;
    (*(W187Rtc *)sInitialized_rtc_external).x14 = d;
    if (((BOOL (*)(void))RTCi_ReadRawDateTimeAsync)()) {
        return 0;
    }
    (*(W187Rtc *)sInitialized_rtc_external).busy = 0;
    return 3;
}

s32 RTC_GetDateTime(u32 a, u32 b) {
    (*(W187Rtc *)sInitialized_rtc_external).x24 = RTC_GetDateTimeAsync(a, b, (u32)RtcGetResultCallback, 0);
    if ((*(W187Rtc *)sInitialized_rtc_external).x24 == 0) {
        RtcWaitBusy();
    }
    return (*(W187Rtc *)sInitialized_rtc_external).x24;
}

#define RAW_DATETIME ((UnkRawDateTime_020d8b88 *)0x02fffde8)
#define RAW_TIME ((RTCRawTime *)0x02fffdec)
#define RAW_ALARM ((RTCRawAlarm *)0x02fffdec)
#define RAW_STAT ((RTCRawStatus2 *)0x02fffdea)

void RtcCommonCallback(u32 tag, u32 data, BOOL err) {
    UnkRtcWork_020d8b88 *w = (UnkRtcWork_020d8b88 *)&sInitialized_rtc_external;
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
            d[3] = RTC_GetDayOfWeek((W187Date *)d);
            break;
        }
        case 1: {
            u32 *t = w->buf;
            RTCRawTime *raw = RAW_TIME;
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
            d[3] = RTC_GetDayOfWeek((W187Date *)d);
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
                if (RAW_STAT->intr1Mode == 4) {
                    *p = 1;
                } else {
                    *p = 0;
                }
            }
            break;
        case 7:
            {
                u32 *p = w->buf;
                if (RAW_STAT->intr2Mode) {
                    *p = 1;
                } else {
                    *p = 0;
                }
            }
            break;
        case 8: {
            u32 *a = w->buf;
            RTCRawAlarm *raw = RAW_ALARM;
            a[0] = raw->week;
            a[1] = RtcBCD2HEX(raw->hour);
            a[2] = RtcBCD2HEX(raw->minute);
            a[3] = 0;
            if (raw->weekEnable) {
                a[3] += 1;
            }
            if (RAW_ALARM->hourEnable) {
                a[3] += 2;
            }
            if (((RTCRawAlarm *)0x02fffdec)->minuteEnable) {
                a[3] += 4;
            }
            break;
        }
        case 9:
            if (w->seq == 0) {
                if (*w->buf == 1) {
                    if (RAW_STAT->intr1Mode != 4) {
                        w->seq++;
                        RAW_STAT->intr1Mode = 4;
                        if (!((BOOL (*)(void))RTCi_WriteRawStatus2Async)()) {
                            w->seq = 0;
                            ret = 3;
                        }
                    }
                } else {
                    if (RAW_STAT->intr1Mode != 0) {
                        w->seq++;
                        RAW_STAT->intr1Mode = 0;
                        if (!((BOOL (*)(void))RTCi_WriteRawStatus2Async)()) {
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
                    if (!RAW_STAT->intr2Mode) {
                        w->seq++;
                        RAW_STAT->intr2Mode = 1;
                        if (!((BOOL (*)(void))RTCi_WriteRawStatus2Async)()) {
                            w->seq = 0;
                            ret = 3;
                        }
                    }
                } else {
                    if (RAW_STAT->intr2Mode != 0) {
                        w->seq++;
                        RAW_STAT->intr2Mode = 0;
                        if (!((BOOL (*)(void))RTCi_WriteRawStatus2Async)()) {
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

u32 RtcBCD2HEX(u32 bcd) {
    u32 r = 0;
    u32 m;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 0xf) >= 10) {
            return 0;
        }
    }
    for (i = 0, m = 1; i < 8; i++) {
        r += ((bcd >> (i * 4)) & 0xf) * m;
        m *= 10;
    }
    return r;
}

void RtcGetResultCallback(s32 p0) {
    *(u32 *)((u8 *)sInitialized_rtc_external + 0x24) = p0;
}

#pragma thumb reset

// asm: hand-written ARM busy-wait in a Thumb TU; address in ip, which CW never picks here (C gives r1 on every compiler)

asm void RtcWaitBusy(void) {
    ldr ip, =sWork_rtc_external
@1:
    ldr r0, [ip]
    cmp r0, #1
    beq @1
    bx lr
}

