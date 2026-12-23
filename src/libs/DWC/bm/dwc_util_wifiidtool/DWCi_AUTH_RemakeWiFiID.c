#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;      /* 0x00 */
    u64 key;     /* 0x08 */
    u16 f10;     /* 0x10 */
    u16 f12;     /* 0x12 */
} W60Key_02074b80;

void DWCi_BM_GetWiFiInfo(W60Key_02074b80 *o);
void RTC_Init(void);
s32 RTC_GetDate(void *date);
s32 RTC_GetTime(void *time);
s64 RTC_ConvertDateTimeToSecond(void *date, void *time);
BOOL OS_IsTickAvailable(void);
u64 OS_GetTick(void);
void OS_GetMacAddress(u8 *mac);
u64 DWCi_AUTH_EncodeWiFiID(u32 a, u32 b, u8 c, u32 d);

typedef struct {
    u32 x;
    u32 mul;
    u32 add;
} W60Rand_02074b80;

static inline void InitRand_02074b80(W60Rand_02074b80 *r, u32 seed) {
    r->x = seed;
    r->mul = 0x5d588b65;
    r->add = 0x269ec3;
}

static inline u16 Rand_02074b80(W60Rand_02074b80 *r, u16 max) {
    r->x = r->mul * r->x + r->add;
    if (max == 0) {
        return r->x >> 16;
    }
    return ((r->x >> 16) * max) >> 16;
}

BOOL DWCi_AUTH_RemakeWiFiID(W60Key_02074b80 *o) {
    u32 date[4];
    u32 time[3];
    BOOL ret = FALSE;
    u8 mac[6] = {0};
    u8 flag;
    u32 lo;
    u32 seed;
    W60Rand_02074b80 rng;

    DWCi_BM_GetWiFiInfo(o);
    RTC_Init();
    if (RTC_GetDate(date) != 0) {
        return ret;
    }
    if (RTC_GetTime(time) != 0) {
        return ret;
    }
    {
        s64 t = RTC_ConvertDateTimeToSecond(date, time);
        seed = (u32)t;
        if (t < 0) {
            return ret;
        }
    }
    if (OS_IsTickAvailable()) {
        seed += (u32)OS_GetTick;
    }
    OS_GetMacAddress(mac);
    flag = (((mac[0] << 16) | (mac[1] << 8) | mac[2]) != 0x0009bf) ? 1 : 0;
    lo = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    InitRand_02074b80(&rng, seed);
    o->f10 = Rand_02074b80(&rng, 1000);
    o->key = 0;
    while (o->key == 0) {
        Rand_02074b80(&rng, 0);
        while (rng.x == 0 || o->f12 == (u16)rng.x) {
            Rand_02074b80(&rng, 0);
        }
        o->f12 = rng.x;
        o->key = DWCi_AUTH_EncodeWiFiID(*(volatile u16 *)&o->f12, lo, flag, 0);
    }
    return TRUE;
}

#pragma thumb reset
