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

extern UnkWork_0206ddb4 *data_0211bf58;
extern u8 data_020fab20[];

void func_020d74f4(void *p, u32 n);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d5174(void *dst, s32 c, u32 n);
void func_020dfe18(void *ctx, const void *key, u32 len);
void func_020dfe6c(void *ctx, void *dst, u32 len, const void *src);
void func_020d0b8c(const u16 *table, u16 *crcp, const void *data, u32 len);
u16 func_020d0c24(const u16 *table, const void *data, u32 len);
s32 func_0206dd9c(s32 v);

static inline u16 Crc_0206ddb4(const UnkEntry_0206ddb4 *e)
{
    func_020d0b8c(data_0211bf58->crcTab, &data_0211bf58->crc, e, 0x6e);
    return func_020d0c24(data_0211bf58->crcTab, e, 0x6e);
}

#pragma thumb on
void func_0206ddb4(void *arg) {
    UnkCbArg_0206ddb4 *cb = (UnkCbArg_0206ddb4 *)arg;
    u32 i;
    u8 key[8];
    func_020d74f4(data_0211bf58->buf, 0x400);
    if (cb->errcode == 0 && cb->state == 5) {
        for (i = 0; i < cb->count; i++) {
            UnkDesc_0206ddb4 *d = cb->desc[i];
            UnkGame_0206ddb4 *gi = &d->gi;
            if (gi->fa + 0x10 == 0x80 && gi->f0 == 1 && d->gi.ggid == 0x857) {
                BOOL found = FALSE;
                u32 j;
                for (j = 0; j < data_0211bf58->num; j++) {
                    if (data_0211bf58->tab[j] == cb->desc[i]->gi.f8) {
                        found = TRUE;
                        break;
                    }
                }
                if (found != TRUE) {
                    u16 crc;
                    UnkCbArg_0206ddb4 *pp;
                    func_020d5208(cb->desc[i]->f50, &data_0211bf58->ent[data_0211bf58->idx], 0x70);
                    func_020d5208(data_020fab20, key, 4);
                    pp = (UnkCbArg_0206ddb4 *)((u8 *)cb + i * 4);
                    func_020d5208(pp->desc[0]->f6, key + 4, 4);
                    func_020dfe18(data_0211bf58->rc4, key, 8);
                    func_020dfe6c(data_0211bf58->rc4, &data_0211bf58->ent[data_0211bf58->idx], 0x70, &data_0211bf58->ent[data_0211bf58->idx]);
                    crc = Crc_0206ddb4(&data_0211bf58->ent[data_0211bf58->idx]);
                    if (crc != data_0211bf58->ent[data_0211bf58->idx].crc && data_0211bf58->ent[data_0211bf58->idx].crc != 0) {
                        func_020d5174(&data_0211bf58->ent[data_0211bf58->idx], 0, 0x70);
                    } else {
                        data_0211bf58->tab2[data_0211bf58->idx] = func_0206dd9c((u8)pp->desc[0]->f2);
                        data_0211bf58->tab[data_0211bf58->idx] = pp->desc[0]->gi.f8;
                        data_0211bf58->idx = (data_0211bf58->idx + 1) % 16;
                        data_0211bf58->num++;
                        if (data_0211bf58->num > 16) {
                            data_0211bf58->num = 16;
                        }
                    }
                }
            }
        }
    }
    data_0211bf58->state = 2;
    if (data_0211bf58->cb != 0) {
        data_0211bf58->cb(arg);
    }
}
#pragma thumb reset
