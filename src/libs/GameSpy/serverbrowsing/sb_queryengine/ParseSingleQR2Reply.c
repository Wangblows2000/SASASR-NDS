#include <nitro/types.h>

typedef struct UnkConn_020b2458 {
    u8 pad0[0x14];
    u8 flags;
    u8 pad15[0x1c - 0x15];
    u32 f1c;
    s32 f20;
    u8 pad24[4];
    u8 f28;
} UnkConn_020b2458;

typedef struct UnkCtx_020b2458 UnkCtx_020b2458;
typedef void (*UnkCb_020b2458)(UnkCtx_020b2458 *c, int ev, UnkConn_020b2458 *k, void *arg);

struct UnkCtx_020b2458 {
    u8 pad0[8];
    u8 list[0x2c - 8];
    u8 ids[0x40 - 0x2c];
    s32 count;
    UnkCb_020b2458 cb;
    void *cbArg;
};

extern void *qr2_registered_key_list[];
extern char data_021135b4[];

s32 atoi(const s8 *s);
void FIFORemove(void *list, UnkConn_020b2458 *k);
void QEStartQuery(UnkCtx_020b2458 *c, UnkConn_020b2458 *k);
s32 NTSLengthSB(const s8 *buf, s32 len);
s32 qr2_internal_is_master_only_key(void *p);
void SBServerAddKeyValue(UnkConn_020b2458 *k, void *p, const s8 *buf);
s32 strncmp(const void *a, const void *b, u32 n);
void SBServerParseQR2FullKeysSplit(UnkConn_020b2458 *k, const s8 *buf, s32 len);
void SBServerParseQR2FullKeysSingle(UnkConn_020b2458 *k, const s8 *buf, s32 len);
u32 current_time(void);

#pragma thumb on
void ParseSingleQR2Reply(UnkCtx_020b2458 *c, UnkConn_020b2458 *k, const s8 *buf, s32 len) {
    s32 i;
    s32 n;
    if (buf[0] != 0 && buf[0] != 9) {
        return;
    }
    len -= 5;
    buf += 5;
    if (k->flags & 0x80) {
        k->flags &= 0x7f;
        if (len > 0) {
            k->f20 = atoi(buf);
            FIFORemove(c->list, k);
            QEStartQuery(c, k);
            c->cb(c, 3, k, c->cbArg);
            return;
        }
    } else if (k->flags & 4) {
        for (i = 0; i < c->count; i++) {
            n = NTSLengthSB(buf, len);
            if (n < 0) {
                break;
            }
            if (qr2_internal_is_master_only_key(qr2_registered_key_list[c->ids[i]]) == 0) {
                SBServerAddKeyValue(k, qr2_registered_key_list[c->ids[i]], buf);
            }
            buf += n;
            len -= n;
        }
        k->flags |= 0x41;
    } else {
        if (buf[0] != 0 && strncmp(data_021135b4, buf, 8) == 0) {
            SBServerParseQR2FullKeysSplit(k, buf, len);
            if (k->f28 != 0xff) {
                return;
            }
            k->flags |= 0x43;
        } else {
            SBServerParseQR2FullKeysSingle(k, buf, len);
            k->flags |= 0x43;
        }
    }
    k->flags &= 0xf3;
    k->f1c = current_time() - k->f1c;
    FIFORemove(c->list, k);
    c->cb(c, 0, k, c->cbArg);
}
#pragma thumb reset
