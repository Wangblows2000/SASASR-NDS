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

extern void *data_02113140[];
extern char data_021135b4[];

s32 func_020e49ac(const s8 *s);
void func_020b217c(void *list, UnkConn_020b2458 *k);
void func_020b21c4(UnkCtx_020b2458 *c, UnkConn_020b2458 *k);
s32 func_020b3860(const s8 *buf, s32 len);
s32 func_020b1eb8(void *p);
void func_020b2864(UnkConn_020b2458 *k, void *p, const s8 *buf);
s32 func_020e392c(const void *a, const void *b, u32 n);
void func_020b2bdc(UnkConn_020b2458 *k, const s8 *buf, s32 len);
void func_020b2aac(UnkConn_020b2458 *k, const s8 *buf, s32 len);
u32 func_0209c198(void);

#pragma thumb on
void func_020b2458(UnkCtx_020b2458 *c, UnkConn_020b2458 *k, const s8 *buf, s32 len) {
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
            k->f20 = func_020e49ac(buf);
            func_020b217c(c->list, k);
            func_020b21c4(c, k);
            c->cb(c, 3, k, c->cbArg);
            return;
        }
    } else if (k->flags & 4) {
        for (i = 0; i < c->count; i++) {
            n = func_020b3860(buf, len);
            if (n < 0) {
                break;
            }
            if (func_020b1eb8(data_02113140[c->ids[i]]) == 0) {
                func_020b2864(k, data_02113140[c->ids[i]], buf);
            }
            buf += n;
            len -= n;
        }
        k->flags |= 0x41;
    } else {
        if (buf[0] != 0 && func_020e392c(data_021135b4, buf, 8) == 0) {
            func_020b2bdc(k, buf, len);
            if (k->f28 != 0xff) {
                return;
            }
            k->flags |= 0x43;
        } else {
            func_020b2aac(k, buf, len);
            k->flags |= 0x43;
        }
    }
    k->flags &= 0xf3;
    k->f1c = func_0209c198() - k->f1c;
    func_020b217c(c->list, k);
    c->cb(c, 0, k, c->cbArg);
}
#pragma thumb reset
