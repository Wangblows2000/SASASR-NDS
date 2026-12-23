#include <nitro/types.h>

typedef struct {
    u16 f0;
    u8 pad2[2];
    u32 ggid;
    u16 f8;
    u8 fa;
    u8 padb[5];
} UnkGame_0206ddb4;

typedef struct {
    u8 pad0[2];
    u16 f2;
    u8 pad4[2];
    u8 f6[4];
    u8 padA[0x40 - 0xa];
    UnkGame_0206ddb4 gi;
    u8 f50[0x70];
} UnkDesc_0206ddb4;

typedef struct {
    u16 f0;
    u16 errcode;
    u8 pad4[4];
    u16 state;
    u8 padA[4];
    u16 count;
    UnkDesc_0206ddb4 *desc[1];
} UnkCbArg_0206ddb4;

typedef struct {
    u8 f0[0x6e];
    u16 crc;
} UnkEntry_0206ddb4;

typedef struct {
    u8 pad0[0xf00];
    u8 buf[0x400];
    u8 scan[0x44];
    void (*cb)(void *);
    UnkEntry_0206ddb4 ent[16];
    u16 tab2[16];
    u16 tab[16];
    s32 num;
    s32 idx;
    s32 state;
    u16 crc;
    u16 crcTab[0x100];
    u8 rc4[1];
} UnkWork_0206ddb4;

extern UnkWork_0206ddb4 *sWork_wds;
extern u8 kBeaconKeyPrefix_wds[];

void DC_InvalidateRange(void *p, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void MI_CpuFill8(void *dst, s32 c, u32 n);
void CRYPTO_RC4Init(void *ctx, const void *key, u32 len);
void CRYPTO_RC4Encrypt(void *ctx, void *dst, u32 len, const void *src);
void MATHi_CRC16UpdateRev(const u16 *table, u16 *crcp, const void *data, u32 len);
u16 MATH_CalcCRC16(const u16 *table, const void *data, u32 len);
s32 WDSi_ConvertRssi(s32 v);

static inline u16 Crc_0206ddb4(const UnkEntry_0206ddb4 *e)
{
    MATHi_CRC16UpdateRev(sWork_wds->crcTab, &sWork_wds->crc, e, 0x6e);
    return MATH_CalcCRC16(sWork_wds->crcTab, e, 0x6e);
}

#pragma thumb on
void WDSi_ScanCallback(void *arg) {
    UnkCbArg_0206ddb4 *cb = (UnkCbArg_0206ddb4 *)arg;
    u32 i;
    u8 key[8];
    DC_InvalidateRange(sWork_wds->buf, 0x400);
    if (cb->errcode == 0 && cb->state == 5) {
        for (i = 0; i < cb->count; i++) {
            UnkDesc_0206ddb4 *d = cb->desc[i];
            UnkGame_0206ddb4 *gi = &d->gi;
            if (gi->fa + 0x10 == 0x80 && gi->f0 == 1 && d->gi.ggid == 0x857) {
                BOOL found = FALSE;
                u32 j;
                for (j = 0; j < sWork_wds->num; j++) {
                    if (sWork_wds->tab[j] == cb->desc[i]->gi.f8) {
                        found = TRUE;
                        break;
                    }
                }
                if (found != TRUE) {
                    u16 crc;
                    UnkCbArg_0206ddb4 *pp;
                    MI_CpuCopy8(cb->desc[i]->f50, &sWork_wds->ent[sWork_wds->idx], 0x70);
                    MI_CpuCopy8(kBeaconKeyPrefix_wds, key, 4);
                    pp = (UnkCbArg_0206ddb4 *)((u8 *)cb + i * 4);
                    MI_CpuCopy8(pp->desc[0]->f6, key + 4, 4);
                    CRYPTO_RC4Init(sWork_wds->rc4, key, 8);
                    CRYPTO_RC4Encrypt(sWork_wds->rc4, &sWork_wds->ent[sWork_wds->idx], 0x70, &sWork_wds->ent[sWork_wds->idx]);
                    crc = Crc_0206ddb4(&sWork_wds->ent[sWork_wds->idx]);
                    if (crc != sWork_wds->ent[sWork_wds->idx].crc && sWork_wds->ent[sWork_wds->idx].crc != 0) {
                        MI_CpuFill8(&sWork_wds->ent[sWork_wds->idx], 0, 0x70);
                    } else {
                        sWork_wds->tab2[sWork_wds->idx] = WDSi_ConvertRssi((u8)pp->desc[0]->f2);
                        sWork_wds->tab[sWork_wds->idx] = pp->desc[0]->gi.f8;
                        sWork_wds->idx = (sWork_wds->idx + 1) % 16;
                        sWork_wds->num++;
                        if (sWork_wds->num > 16) {
                            sWork_wds->num = 16;
                        }
                    }
                }
            }
        }
    }
    sWork_wds->state = 2;
    if (sWork_wds->cb != 0) {
        sWork_wds->cb(arg);
    }
}
#pragma thumb reset
