#ifndef W33_TRANS_H
#define W33_TRANS_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* per-aid record, 0x38 bytes */
typedef struct W33Conn {
    void *buf;          /* 0x00 */
    void *recvBuf;      /* 0x04 */
    s32 recvBufSize;    /* 0x08 */
    u32 done;           /* 0x0c */
    s32 unk10;          /* 0x10 */
    u32 total;          /* 0x14 */
    s32 unk18;          /* 0x18 */
    u8 busy;            /* 0x1c */
    u8 unk1D;           /* 0x1d */
    u8 unk1E;           /* 0x1e */
    u8 pad1F[3];
    u16 type;           /* 0x22 */
    u32 time[2];        /* 0x24 (u64) */
    u32 unk2C;          /* 0x2c */
    u32 time2[2];       /* 0x30 (u64) */
} W33Conn;

typedef void (*W33TransCb)(u32, u8, u32);
typedef void (*W33RecvCb)(u8, void *, s32, u32);

typedef struct W33Trans {
    W33Conn conn[32];   /* 0x000 */
    W33TransCb sendCb;  /* 0x700 */
    W33RecvCb recvCb;   /* 0x704 */
    u32 unk708;         /* 0x708 */
    u8 pad70C[4];
    u32 sendArg;        /* 0x710 */
    u32 recvArg;        /* 0x714 */
    u8 pad718[0x720 - 0x718];
    u16 maxSize;        /* 0x720 */
    u8 pad722[2];
    u32 unk724;         /* 0x724 */
} W33Trans;

extern W33Trans *sTransWork_dwc_transport;

typedef struct W33Hdr {
    u32 size;
    u16 type;
    u8 tag[2];
} W33Hdr;

#ifdef __cplusplus
}
#endif
#endif
