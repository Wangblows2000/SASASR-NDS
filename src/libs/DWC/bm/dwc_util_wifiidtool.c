#include <nitro/types.h>
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/rtc/convert.h"
#include "libs/NitroSDK/rtc/external.h"

#pragma thumb on

u64 DWCi_AUTH_EncodeWiFiID(u32 a, u32 b, u32 c, u32 d) {
    union {
        u64 v;
        u8 b[8];
    } u;
    u8 tmp[8];
    s32 i;

    u.v = (((u64)a & 0xffff) << 27) | ((((u64)b & 0xffffff) << 3) | (((u64)d & 3) | (((u64)c & 1) << 2)));
    for (i = 0; i < 6; i++) {
        u.b[i] ^= 0xd6;
    }
    for (i = 0; i < 5; i++) {
        u.b[i] = (kNibbleTable_dwc_util_wifiidtool[(u.b[i] >> 4) & 0xf] << 4) | kNibbleTable_dwc_util_wifiidtool[u.b[i] & 0xf];
    }
    MI_CpuCopy8(&u, tmp, 8);
    for (i = 0; i < 5; i++) {
        u.b[kBytePermutation_dwc_util_wifiidtool[i]] = tmp[i];
    }
    u.b[7] = 0;
    u.b[6] = 0;
    u.b[5] &= 7;
    u.v <<= 1;
    u.b[0] |= (u.b[5] >> 3) & 1;
    for (i = 0; i < 6; i++) {
        u.b[i] ^= 0x67;
    }
    u.b[7] = 0;
    u.b[6] = 0;
    u.b[5] &= 7;
    return u.v;
}

static inline void InitRand_020749d4(DWCFriendData *r, u32 seed) {
    r->word0 = seed;
    r->word1 = 0x5d588b65;
    r->word2 = 0x269ec3;
}

static inline u16 Rand_020749d4(DWCFriendData *r, u16 max) {
    r->word0 = r->word1 * r->word0 + r->word2;
    if (max == 0) {
        return r->word0 >> 16;
    }
    return ((r->word0 >> 16) * max) >> 16;
}

BOOL DWCi_AUTH_GetNewWiFiInfo(DWCWiFiInfo *o) {
    u32 date[4];
    u32 time[3];
    u8 mac[8];
    u8 flag;
    u32 lo;
    u32 seed;
    DWCFriendData rng;

    ((void (*)(void))DWCi_BM_GetWiFiInfo)();
    RTC_Init();
    if (RTC_GetDate((s32)date) != 0) {
        return FALSE;
    }
    if (RTC_GetTime((s32)time) != 0) {
        return FALSE;
    }
    {
        s64 t = RTC_ConvertDateTimeToSecond(date, time);
        seed = (u32)t;
        if (t < 0) {
            return FALSE;
        }
    }
    if (OS_IsTickAvailable()) {
        seed += (u32)OS_GetTick;
    }
    OS_GetMacAddress((s32)mac);
    flag = (((mac[0] << 16) | (mac[1] << 8) | mac[2]) != 0x0009bf) ? 1 : 0;
    lo = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    InitRand_020749d4(&rng, seed);
    o->password = Rand_020749d4(&rng, 1000);
    o->userId = 0;
    if (o->randomHistory == 0) {
        *(u32 *)&o->tempUserId = 0;
        *((u32 *)&o->tempUserId + 1) = 0;
        while (o->tempUserId == 0) {
            Rand_020749d4(&rng, 0);
            while (rng.word0 == 0) {
                Rand_020749d4(&rng, 0);
            }
            o->randomHistory = rng.word0;
            o->tempUserId = ((u64 (*)(u32, u32, u8, u32))DWCi_AUTH_EncodeWiFiID)(o->randomHistory, lo, flag, 0);
        }
    } else {
        *(u32 *)&o->tempUserId = 0;
        *((u32 *)&o->tempUserId + 1) = 0;
        while (o->tempUserId == 0) {
            o->randomHistory++;
            o->tempUserId = ((u64 (*)(u32, u32, u8, u32))DWCi_AUTH_EncodeWiFiID)(o->randomHistory, lo, flag, 0);
        }
    }
    return TRUE;
}

BOOL DWCi_AUTH_MakeWiFiID(u8 *buf) {
    u8 info[0x14];
    if (!DWCi_AUTH_GetNewWiFiInfo((DWCWiFiInfo *)info)) {
        return FALSE;
    }
    if (DWCi_BM_SetWiFiInfo((u32)info, buf)) {
        return TRUE;
    }
    return FALSE;
}

BOOL DWCi_AUTH_UpDateWiFiID(DWCWiFiInfo *dst, void *buf) {
    DWCWiFiInfo cur;
    DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)&cur);
    dst->userId = dst->tempUserId;
    dst->tempUserId = cur.tempUserId;
    if (DWCi_BM_SetWiFiInfo((u32)dst, buf)) {
        return TRUE;
    }
    return FALSE;
}

static inline void InitRand_02074b80(DWCFriendData *r, u32 seed) {
    r->word0 = seed;
    r->word1 = 0x5d588b65;
    r->word2 = 0x269ec3;
}

static inline u16 Rand_02074b80(DWCFriendData *r, u16 max) {
    r->word0 = r->word1 * r->word0 + r->word2;
    if (max == 0) {
        return r->word0 >> 16;
    }
    return ((r->word0 >> 16) * max) >> 16;
}

BOOL DWCi_AUTH_RemakeWiFiID(DWCWiFiInfo *o) {
    u32 date[4];
    u32 time[3];
    BOOL ret = FALSE;
    u8 mac[6] = {0};
    u8 flag;
    u32 lo;
    u32 seed;
    DWCFriendData rng;

    DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)o);
    RTC_Init();
    if (RTC_GetDate((s32)date) != 0) {
        return ret;
    }
    if (RTC_GetTime((s32)time) != 0) {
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
    OS_GetMacAddress((s32)mac);
    flag = (((mac[0] << 16) | (mac[1] << 8) | mac[2]) != 0x0009bf) ? 1 : 0;
    lo = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    InitRand_02074b80(&rng, seed);
    o->password = Rand_02074b80(&rng, 1000);
    o->tempUserId = 0;
    while (o->tempUserId == 0) {
        Rand_02074b80(&rng, 0);
        while (rng.word0 == 0 || o->randomHistory == (u16)rng.word0) {
            Rand_02074b80(&rng, 0);
        }
        o->randomHistory = rng.word0;
        o->tempUserId = ((u64 (*)(u32, u32, u8, u32))DWCi_AUTH_EncodeWiFiID)(*(volatile u16 *)&o->randomHistory, lo, flag, 0);
    }
    return TRUE;
}

void DWC_Auth_GetId(DWCAuthId *out) {
    DWCWiFiInfo cur;
    DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)&cur);
    out->userId = cur.userId;
    out->tempUserId = cur.tempUserId;
    if (cur.userId == 0) {
        out->isAuthentic = 0;
    } else {
        out->isAuthentic = 1;
    }
}

BOOL DWC_Auth_CheckWiFiIDNeedCreate(void) {
    DWCWiFiInfo cur;
    DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)&cur);
    if (cur.tempUserId == 0 && cur.userId == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

