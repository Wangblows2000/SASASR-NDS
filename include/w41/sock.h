#ifndef W41_SOCK_H
#define W41_SOCK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W41Seg {
    u32 start;
    u32 len;
    u32 age;
} W41Seg;

typedef struct W41Pcb {
    u32 owner;      /* 0x00 */
    s32 state;      /* 0x04 */
    u8 type;        /* 0x08 */
    u8 pad9;
    u16 lport;      /* 0x0a */
    u8 padc[4];
    u32 iss;        /* 0x10 */
    u32 lip;        /* 0x14 */
    u16 rport;      /* 0x18 */
    u16 pad1a;
    u32 ip;         /* 0x1c */
    u32 f20;        /* 0x20 */
    u32 rcvnxt;     /* 0x24 */
    u32 f28;        /* 0x28 */
    u32 time;       /* 0x2c */
    u16 wnd;        /* 0x30 */
    u8 retry;       /* 0x32 */
    u8 sack;        /* 0x33 */
    u32 ack;        /* 0x34 */
    u16 f38;        /* 0x38 */
    u16 mss;        /* 0x3a */
    u32 sndnxt;     /* 0x3c */
    u32 f40;        /* 0x40 */
    u32 f44;        /* 0x44 */
    u32 cap;        /* 0x48 */
    u8 *buf;        /* 0x4c */
    u32 got;        /* 0x50 */
    u8 pad54[0x14];
    u8 *pend;       /* 0x68 */
    u32 pendlen;    /* 0x6c */
    W41Seg seg[3];  /* 0x70 */
} W41Pcb;

typedef struct W41Sock {
    u8 pad[0x68];
    struct W41Sock *next; /* 0x68 */
    u8 pad2[0x38];
    W41Pcb *pcb;          /* 0xa4 */
} W41Sock;

#ifdef __cplusplus
}
#endif
#endif
