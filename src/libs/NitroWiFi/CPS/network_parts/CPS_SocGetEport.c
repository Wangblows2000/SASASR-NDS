#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_02121dd8_CPS_SocGetEport UnkStruct_02121dd8_CPS_SocGetEport;
typedef struct UnkStruct_02129724_CPS_SocGetEport UnkStruct_02129724_CPS_SocGetEport;
typedef struct W41Pcb W41Pcb;
typedef struct W41Seg W41Seg;
typedef struct W41Sock_CPS_SocGetEport W41Sock_CPS_SocGetEport;

struct UnkStruct_02121dd8_CPS_SocGetEport {
    u8 closed;         /* 0x00 */
    u8 abort;          /* 0x01 */
    u8 pad2[2];
    u16 mtu;           /* 0x04 */
    u16 port;          /* 0x06 */
    u16 seq;           /* 0x08 */
    u8 pada[0xe];
    s32 (*poll)(void); /* 0x18 */
    u32 server;        /* 0x1c */
    u8 pad20[0x10];
    u32 xid;           /* 0x30 */
    u32 f34;           /* 0x34 */
    u32 reqip;         /* 0x38 */
    u32 lease;         /* 0x3c */
    u32 renew;         /* 0x40 */
    u8 pad44[0xc];
    u32 ip;            /* 0x50 */
    u8 pad54[0x24];
    u64 seed;          /* 0x78 */
};

struct W41Seg {
    u32 start;
    u32 len;
    u32 age;
};

struct W41Pcb {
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
};

struct W41Sock_CPS_SocGetEport {
    u8 pad[0x68];
    struct W41Sock_CPS_SocGetEport *next; /* 0x68 */
    u8 pad2[0x38];
    W41Pcb *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_CPS_SocGetEport { u8 pad[8]; W41Sock_CPS_SocGetEport *list; };

#define W41_SWAP16(x) ((u16)(((x) >> 8) | ((x) << 8)))
#define W41_IPADDR(p, off) (((u32)W41_SWAP16(*(u16 *)((u8 *)(p) + (off))) << 16) | W41_SWAP16(*(u16 *)((u8 *)(p) + (off) + 2)))

extern UnkStruct_02121dd8_CPS_SocGetEport wfailed;

#pragma thumb on

extern UnkStruct_02129724_CPS_SocGetEport OSi_ThreadInfo;

u16 CPS_SocGetEport(void) {
    BOOL used;
    W41Sock_CPS_SocGetEport *s;
    W41Sock_CPS_SocGetEport *list;
    W41Pcb *c;
    do {
        used = FALSE;
        wfailed.port++;
        if (wfailed.port < 0x400 || wfailed.port >= 5000) wfailed.port = 0x400;
        for (s = OSi_ThreadInfo.list; s != 0; s = s->next) {
            c = s->pcb;
            if (c != 0 && c->owner != 0 && c->lport == wfailed.port) {
                used = TRUE;
                break;
            }
        }
    } while (used);
    return wfailed.port;
}

#pragma thumb reset
