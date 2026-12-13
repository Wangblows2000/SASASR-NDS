#include <nitro/types.h>

typedef struct {
    u8 buf[4][0x200];
    u16 seq[4];       /* 0x800 */
    u16 cur;          /* 0x808 */
    u16 sendIdx;      /* 0x80a */
    u8 _80c[0x81c - 0x80c];
    u16 state;        /* 0x81c */
} UnkCtx_020df838;

typedef struct {
    u16 apiid;
    u16 err;          /* 0x02 */
    u8 _4[6];
    u16 port;         /* 0x0a */
    u8 _c[0x1a - 0xc];
    u16 seq;          /* 0x1a */
    u32 _1c;
    UnkCtx_020df838 *ctx;  /* 0x20 */
} UnkArg_020df838;

typedef struct {
    u8 _0[0xcc];
    void (*cb[16])(void *);  /* 0xcc */
    void *arg[16];           /* 0x10c */
} UnkWm_020df838;

UnkWm_020df838 *func_020de228(void);
s32 func_020de59c(void);
void func_020df8c8(void *);
void func_020df98c(void *);

#pragma thumb on
void func_020df838(UnkArg_020df838 *a) {
    UnkWm_020df838 *wm = func_020de228();
    UnkCtx_020df838 *c = wm->arg[a->port];
    void (*cb)(void *) = wm->cb[a->port];
    s32 x;

    if ((cb == func_020df8c8 || cb == func_020df98c) && c != NULL && c == a->ctx) {
        x = func_020de59c();
        if (a->err == 0) {
            if (x == 0) {
                c->seq[c->sendIdx] = a->seq >> 1;
                c->sendIdx = (c->sendIdx + 1) & 3;
            }
        } else if (a->err == 10) {
            if (x != 0) {
                c->sendIdx = (c->sendIdx + 3) & 3;
            }
            c->state = 4;
        } else {
            c->state = 5;
        }
    }
}
#pragma thumb reset
