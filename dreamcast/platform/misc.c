/* Small services: clock (RTC_*), power (PM_*) and touch screen (TP_*). */
#include <string.h>
#include <time.h>
#include <kos/rtc.h>
#include "dc_platform.h"

void OS_ResetSystem(s32 parameter);             /* os.c */

/* --- clock ------------------------------------------------------------------------------------- */

typedef struct { u32 year, month, day, week; } RTCDate; /* year from 2000, week 0 = Sunday */
typedef struct { u32 hour, minute, second; } RTCTime;

static struct tm now(void)
{
    time_t t = rtc_unix_secs();
    struct tm out;
    gmtime_r(&t, &out);                         /* the console clock has no time zone */
    return out;
}

void RTC_Init(void) {}

s32 RTC_GetTime(RTCTime *out)
{
    struct tm t = now();
    *out = (RTCTime){ t.tm_hour, t.tm_min, t.tm_sec };
    return 0;
}

s32 RTC_GetDate(RTCDate *out)
{
    struct tm t = now();
    *out = (RTCDate){ (t.tm_year + 1900) % 100, t.tm_mon + 1, t.tm_mday, t.tm_wday };
    return 0;
}

/* --- power: the console has no lid, no sleep mode and no display switch --------------------------- */

static BOOL sDisplayOn = TRUE;

void PM_Init(void) {}
BOOL PM_SetLCDPower(s32 on) { sDisplayOn = on != 0; return TRUE; }
BOOL PM_GetLCDPower(void) { return sDisplayOn; }
void PM_GoSleepMode(s32 trigger, s32 logic, s32 keys) { (void)trigger; (void)logic; (void)keys; }
void PM_ForceToPowerOff(void) { OS_ResetSystem(0); } /* back to the start of the program */
void PM_PrependPreSleepCallback(void *info) { (void)info; }
void PM_AppendPostSleepCallback(void *info) { (void)info; }
void PM_DeletePreSleepCallback(void *info) { (void)info; }
void PM_DeletePostSleepCallback(void *info) { (void)info; }

/* --- touch screen: never touched. Every menu also works with the buttons ---------------------------- */

typedef struct { u16 x, y, touch, validity; } TPData;
#define TP_INVALID_XY 3

void TP_Init(void) {}
BOOL TP_GetUserInfo(void *calibrate) { memset(calibrate, 0, 8); return TRUE; }
void TP_SetCalibrateParam(const void *calibrate) { (void)calibrate; }
void TP_RequestSamplingAsync(void) {}
BOOL TP_CheckBusy(u32 flags) { (void)flags; return FALSE; }
BOOL TP_WaitAllBusy(void) { return TRUE; }

u32 TP_GetCalibratedResult(TPData *out)
{
    *out = (TPData){ 0, 0, 0, TP_INVALID_XY };
    return 0;
}
