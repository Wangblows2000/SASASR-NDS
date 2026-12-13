#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 *buf;            /* 0x00 */
    void *recvBuf;      /* 0x04 */
    s32 recvBufSize;    /* 0x08 */
    s32 done;           /* 0x0c */
    s32 unk10;          /* 0x10 */
    s32 total;          /* 0x14 */
    s32 unk18;          /* 0x18 */
    u8 busy;            /* 0x1c */
    u8 pad1D[7];
    u64 time;           /* 0x24 */
    u32 interval;       /* 0x2c */
    u64 time2;          /* 0x30 */
} UnkConn_0209a590;

typedef struct {
    UnkConn_0209a590 conn[32];                  /* 0x000 */
    void (*sendCb)(s32, u8, u32);               /* 0x700 */
    void (*recvCb)(void);                       /* 0x704 */
    void (*keepCb)(u8, u32);                    /* 0x708 */
    u8 pad70C[4];
    u32 sendArg;                                /* 0x710 */
    u32 recvArg;                                /* 0x714 */
    u32 keepArg;                                /* 0x718 */
    u8 pad71C[4];
    u16 maxSize;                                /* 0x720 */
} UnkTrans_0209a590;

extern UnkTrans_0209a590 *data_02120d5c;

s32 func_02091844(u8 **);
u64 func_020d7dd8(void);
u32 func_0209a4d0(void);
BOOL func_0209195c(void);
BOOL func_02099690(void);
BOOL func_02098eb0(void);
u8 func_02091814(void);
UnkConn_0209a590 *func_0209a7f8(u8);
void func_02091c64(u8);
void func_02099090(u32);
u8 func_020922c0(void);
void func_02099fa4(void);
BOOL func_020918c4(u8);
s32 func_0209a808(u8);
s32 func_0209ad6c(u8);
void func_0209a830(u8, u8 *, s32, u32);

void func_0209a590(void) {
    u8 *list;
    s32 n;
    u32 timeout;
    u32 iv;
    void (*cb)(u8, u32);
    s32 i;
    UnkTrans_0209a590 *t;

    if (data_02120d5c == NULL) {
        return;
    }
    n = func_02091844(&list);
    {
        u64 now;
        u8 aid;
        now = func_020d7dd8();
        timeout = func_0209a4d0();
        if (func_0209195c() || (func_02099690() && func_02098eb0())) {
            for (i = 0; i < n; i++) {
                aid = list[i];
                if (aid != func_02091814()) {
                    if ((u32)((now - func_0209a7f8(aid)->time2) * 64 / 0x82ea) > timeout) {
                        func_02091c64(aid);
                        func_02099090(1);
                    }
                }
            }
        } else {
            aid = func_020922c0();
            if (aid != 0xff && aid != func_02091814()) {
                if ((u32)((now - func_0209a7f8(aid)->time2) * 64 / 0x82ea) > timeout) {
                    func_02091c64(aid);
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        u64 now;
        UnkConn_0209a590 *c;
        u8 aid;
        s32 sz;
        s32 len;
        aid = list[i];
        func_02099fa4();
        if (func_020918c4(aid)) {
            now = func_020d7dd8();
            c = func_0209a7f8(aid);
            t = data_02120d5c;
            if ((cb = t->keepCb) != NULL && (iv = c->interval) != 0) {
                if ((u32)((now - c->time) * 64 / 0x82ea) > iv) {
                    cb(aid, t->keepArg);
                    c->time = now;
                }
            }
        }
        if (aid != func_02091814() && func_0209a808(aid) == 1) {
            c = func_0209a7f8(aid);
            len = c->total - c->done;
            sz = data_02120d5c->maxSize;
            if (len <= sz) {
                sz = len;
            }
            if (func_0209ad6c(aid) >= sz) {
                func_0209a830(aid, c->buf + c->done, sz, 1);
                c->done += sz;
                if (c->done == c->total) {
                    len = c->total;
                    c->busy = 0;
                    c->buf = NULL;
                    c->done = 0;
                    c->total = 0;
                    {
                        UnkTrans_0209a590 *t2 = data_02120d5c;
                        if (t2->sendCb != NULL) {
                            t2->sendCb(len, aid, t2->sendArg);
                        }
                    }
                }
            }
        }
    }
}

#pragma thumb reset
