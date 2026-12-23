#include <nitro/types.h>
#include "libs/DWC/wds/wds.h"
#include "libs/NitroSDK/crypto/rc4.h"
#include "libs/NitroSDK/crypto/rc4s_arm4cw.h"
#include "libs/NitroSDK/math/crc.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkCbArg_0206ddb4 UnkCbArg_0206ddb4;
typedef struct UnkDesc_0206ddb4 UnkDesc_0206ddb4;
typedef struct UnkGame_0206ddb4 UnkGame_0206ddb4;
typedef struct UnkScan_0206e054 UnkScan_0206e054;
typedef struct UnkWork_0206e054 UnkWork_0206e054;

struct UnkScan_0206e054 {
    u8 *buf;
    u16 bufSize;
    u16 channel;
    u16 maxTime;
    u8 bssid[6];
    u16 scanType;
    u8 pad12[0x32];
    void *cb;
};

struct UnkWork_0206e054 {
    u8 pad0[0xf00];
    u8 buf[0x400];
    UnkScan_0206e054 scan;
    u8 pad1348[0x748];
    s32 state;
};

struct UnkGame_0206ddb4 {
    u16 f0;
    u8 pad2[2];
    u32 ggid;
    u16 f8;
    u8 fa;
    u8 padb[5];
};

struct UnkDesc_0206ddb4 {
    u8 pad0[2];
    u16 f2;
    u8 pad4[2];
    u8 f6[4];
    u8 padA[0x40 - 0xa];
    UnkGame_0206ddb4 gi;
    u8 f50[0x70];
};

struct UnkCbArg_0206ddb4 {
    u16 f0;
    u16 errcode;
    u8 pad4[4];
    u16 state;
    u8 padA[4];
    u16 count;
    UnkDesc_0206ddb4 *desc[1];
};

#pragma thumb on

s32 WDSi_ConvertRssi(s32 p0) {
    if ((2 & (s32)p0) != 0) {
        return ((u32)((s32)p0 << 0x16) >> 0x18);
    }
    return ((u32)((((s32)(s32)p0 >> 2) + 0x19) << 0x18) >> 0x18);
}

#pragma thumb reset

static inline u16 Crc_0206ddb4(const WdsApEntry *e)
{
    MATHi_CRC16UpdateRev(sWork_wds->crcTable, &sWork_wds->crc, (const u8 *)e, 0x6e);
    return MATH_CalcCRC16(sWork_wds->crcTable, e, (void *)0x6e);
}

#pragma thumb on
void WDSi_ScanCallback(void *arg) {
    UnkCbArg_0206ddb4 *cb = (UnkCbArg_0206ddb4 *)arg;
    u32 i;
    u8 key[8];
    DC_InvalidateRange(sWork_wds->scanBuf, 0x400);
    if (cb->errcode == 0 && cb->state == 5) {
        for (i = 0; i < cb->count; i++) {
            UnkDesc_0206ddb4 *d = cb->desc[i];
            UnkGame_0206ddb4 *gi = &d->gi;
            if (gi->fa + 0x10 == 0x80 && gi->f0 == 1 && d->gi.ggid == 0x857) {
                BOOL found = FALSE;
                u32 j;
                for (j = 0; j < sWork_wds->entryCount; j++) {
                    if (sWork_wds->tgid[j] == cb->desc[i]->gi.f8) {
                        found = TRUE;
                        break;
                    }
                }
                if (found != TRUE) {
                    u16 crc;
                    UnkCbArg_0206ddb4 *pp;
                    MI_CpuCopy8(cb->desc[i]->f50, &sWork_wds->entries[sWork_wds->writeIndex], 0x70);
                    MI_CpuCopy8(kBeaconKeyPrefix_wds, key, 4);
                    pp = (UnkCbArg_0206ddb4 *)((u8 *)cb + i * 4);
                    MI_CpuCopy8(pp->desc[0]->f6, key + 4, 4);
                    CRYPTO_RC4Init((CRYPTORC4Context *)((u8 *)&sWork_wds->rc4), key, 8);
                    CRYPTO_RC4Encrypt(((u8 *)&sWork_wds->rc4), (const u8 *)&sWork_wds->entries[sWork_wds->writeIndex], 0x70, (u8 *)&sWork_wds->entries[sWork_wds->writeIndex]);
                    crc = Crc_0206ddb4(&sWork_wds->entries[sWork_wds->writeIndex]);
                    if (crc != sWork_wds->entries[sWork_wds->writeIndex].crc && sWork_wds->entries[sWork_wds->writeIndex].crc != 0) {
                        MI_CpuFill8(&sWork_wds->entries[sWork_wds->writeIndex], 0, 0x70);
                    } else {
                        sWork_wds->rssi[sWork_wds->writeIndex] = WDSi_ConvertRssi((u8)pp->desc[0]->f2);
                        sWork_wds->tgid[sWork_wds->writeIndex] = pp->desc[0]->gi.f8;
                        sWork_wds->writeIndex = (sWork_wds->writeIndex + 1) % 16;
                        sWork_wds->entryCount++;
                        if (sWork_wds->entryCount > 16) {
                            sWork_wds->entryCount = 16;
                        }
                    }
                }
            }
        }
    }
    sWork_wds->state = 2;
    if (sWork_wds->callback != 0) {
        sWork_wds->callback(arg);
    }
}

s32 WDS_GetWorkAreaSize(void) {
    return 0x1da0;
}

s32 WDS_Initialize(WdsWork *w, void *cb, void *arg) {
    s32 r;
    if (cb == NULL) {
        return -1;
    }
    sWork_wds = w;
    MI_CpuFill8(sWork_wds, 0, WDS_GetWorkAreaSize());
    sWork_wds->state = 0;
    sWork_wds->crc = 0;
    MATHi_CRC16InitTableRev((u16 *)((u8 *)&sWork_wds->crcTable), 0xa001);
    r = ((s32 (*)(WdsWork *, void *, void *))WM_Initialize)(sWork_wds, cb, arg);
    if (r == 2) {
        r = 0;
    }
    return r;
}

s32 WDS_End(s32 p0) {
    if ((s32)p0 == 0) {
        return -1;
    }
    s32 t0 = *(u32 *)((u8 *)&sWork_wds);
    *(u32 *)((u8 *)t0 + 0x1a90) = 3;
    *(u32 *)((u8 *)&sWork_wds) = 0;
    s32 t1 = ((s32 (*)())WM_End)(p0, 0x1a90, ((u8 *)&sWork_wds), t0);
    s32 v2 = t1;
    if (t1 == 2) {
        v2 = 0;
    }
    return v2;
}

s32 WDS_StartScan(void *cb) {
    s32 r;
    if (cb == NULL) {
        return -1;
    }
    (*(UnkWork_0206e054 * *)&sWork_wds)->scan.buf = (*(UnkWork_0206e054 * *)&sWork_wds)->buf;
    (*(UnkWork_0206e054 * *)&sWork_wds)->scan.bufSize = 0x400;
    (*(UnkWork_0206e054 * *)&sWork_wds)->scan.channel = WM_GetAllowedChannel();
    (*(UnkWork_0206e054 * *)&sWork_wds)->scan.maxTime = WM_GetDispersionScanPeriod();
    (*(UnkWork_0206e054 * *)&sWork_wds)->scan.scanType = 1;
    MI_CpuFill8((*(UnkWork_0206e054 * *)&sWork_wds)->scan.bssid, 0xff, 6);
    (*(UnkWork_0206e054 * *)&sWork_wds)->scan.cb = cb;
    (*(UnkWork_0206e054 * *)&sWork_wds)->state = 1;
    r = WM_StartScanEx(WDSi_ScanCallback, (const WMScanExParam *)&(*(UnkWork_0206e054 * *)&sWork_wds)->scan);
    if (r == 2) {
        r = 0;
    }
    return r;
}

s32 WDS_EndScan(s32 p0) {
    if ((s32)p0 == 0) {
        return -1;
    }
    s32 t0 = *(u32 *)((u8 *)&sWork_wds);
    *(u32 *)((u8 *)t0 + 0x1a90) = 2;
    s32 t1 = ((s32 (*)())WM_EndScan)(p0, 0x1a90, t0, 2);
    s32 v2 = t1;
    if (t1 == 2) {
        v2 = 0;
    }
    return v2;
}

s32 WDS_GetApInfoByIndex(s32 idx, UnkOut_0206e104 *out) {
    if (sWork_wds->state != 2) {
        return -1;
    }
    if (idx < 0 || idx >= sWork_wds->entryCount) {
        return -1;
    }
    MI_CpuFill8(out, 0, 0x78);
    out->f0 = 1;
    out->link = sWork_wds->rssi[idx];
    MI_CpuCopy8(&sWork_wds->entries[idx], out->d, 0x70);
    return 0;
}

s32 WDS_GetApInfoAll(UnkOut_0206e170 *out) {
    s32 i;
    if (sWork_wds->state != 2) {
        return -1;
    }
    MI_CpuFill8(out, 0, 0x780);
    for (i = 0; i < 16; i++) {
        out[i].f0 = 0;
    }
    for (i = 0; i < sWork_wds->entryCount; i++) {
        if (WDS_GetApInfoByIndex(i, (UnkOut_0206e104 *)&out[i]) == -1) {
            break;
        }
    }
    return 0;
}
#pragma thumb reset

