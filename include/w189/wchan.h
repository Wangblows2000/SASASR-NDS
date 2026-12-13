#ifndef W189_WCHAN_H
#define W189_WCHAN_H
#include <nitro/types.h>
#include "w189/sbuf.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct WNotify_w189 {
    s32 type;        /* 0x00 */
    s32 cmd;         /* 0x04 */
    u16 f8;          /* 0x08 */
    u16 bit;         /* 0x0a */
    u8 fc;           /* 0x0c */
    u8 seq;          /* 0x0d */
    u16 val;         /* 0x0e */
    void (*cb)(struct WNotify_w189 *n); /* 0x10 */
} WNotify_w189;

typedef struct WChan_w189 {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    BlkPool_w189 pool; /* 0x0c */
} WChan_w189;

typedef struct WCtx_w189 {
    u8 *buf;                     /* 0x000 */
    u32 f4;                      /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WNotify_w189 *n); /* 0x00c */
    WNotify_w189 notify;         /* 0x010 */
    u8 pad24[0xac - 0x24];       /* 0x024 */
    WChan_w189 ch[16];           /* 0x0ac */
    u8 pad2ec[4];                /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    void *head;                  /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
} WCtx_w189;

/* message header pointed to by buf + 4 */
typedef struct WMsg_w189 {
    u32 type;        /* 0x00 */
    u32 f4;          /* 0x04 */
    u16 mask;        /* 0x08 */
    u16 fa;          /* 0x0a */
    u8 seq;          /* 0x0c */
    u8 pad[0x18 - 0x0d];
    u32 total;       /* 0x18 */
    u8 *base[16];    /* 0x1c */
    u32 *bits[16];   /* 0x5c */
} WMsg_w189;

#ifdef __cplusplus
}
#endif
#endif
