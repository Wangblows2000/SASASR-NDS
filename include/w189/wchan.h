#ifndef W189_WCHAN_H
#define W189_WCHAN_H
#include <nitro/types.h>
#include "w189/sbuf.h"
#ifdef __cplusplus
extern "C" {
#endif

/* request/notification message (0x9c bytes) */
typedef struct WMsg_w189 {
    s32 type;        /* 0x00 */
    s32 cmd;         /* 0x04 */
    u16 mask;        /* 0x08 */
    u16 bit;         /* 0x0a */
    u8 seq;          /* 0x0c */
    u8 ack;          /* 0x0d */
    u16 val;         /* 0x0e */
    void (*cb)(struct WMsg_w189 *m); /* 0x10 */
    u32 f14;         /* 0x14 */
    u32 total;       /* 0x18 */
    u8 *base[16];    /* 0x1c */
    u32 *bits[16];   /* 0x5c */
} WMsg_w189;

/* queued request node (0xa4 bytes) */
typedef struct WReq_w189 {
    struct WReq_w189 *next;  /* 0x00 */
    WMsg_w189 msg;           /* 0x04 */
    void (*cb)(void *arg, WMsg_w189 *m); /* 0xa0 */
} WReq_w189;

typedef struct WChan_w189 {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    BlkPool_w189 pool; /* 0x0c */
} WChan_w189;

/* registered entry (linked from WCtx.head) */
typedef struct WEnt_w189 {
    u32 id;                  /* 0x00 */
    u32 f4;                  /* 0x04 */
    u8 info[0x20];           /* 0x08 */
    struct WEnt_w189 *next;  /* 0x28 */
    u8 *data;                /* 0x2c */
    u16 f30;                 /* 0x30 */
    u16 f32;                 /* 0x32 */
} WEnt_w189;

typedef struct WCtx_w189 {
    WReq_w189 *req;              /* 0x000 */
    WReq_w189 *free;             /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WMsg_w189 *m); /* 0x00c */
    WMsg_w189 notify;            /* 0x010 */
    WChan_w189 ch[16];           /* 0x0ac */
    s32 f2ec;                    /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    WEnt_w189 *head;             /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
    s32 f2fc;                    /* 0x2fc */
    s32 f300;                    /* 0x300 */
    s32 f304;                    /* 0x304 */
    s32 f308;                    /* 0x308 */
    s32 f30c;                    /* 0x30c */
} WCtx_w189;

#ifdef __cplusplus
}
#endif
#endif
