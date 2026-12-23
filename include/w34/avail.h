#ifndef W34_AVAIL_H
#define W34_AVAIL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W34SockAddr {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} W34SockAddr;

/* sAC_gsAvailable: availability-check state (fields at +4/+8/+0xc/+0x11 also have own symbols) */
typedef struct W34Avail {
    s32 sock;           /* 0x00 */
    W34SockAddr addr;   /* 0x04 */
    u8 pkt[0x40];       /* 0x0c */
    s32 pktLen;         /* 0x4c */
    u32 lastSend;       /* 0x50 */
    s32 tries;          /* 0x54 */
} W34Avail;

extern W34Avail sAC_gsAvailable;
extern W34SockAddr data_02120ee8;
extern u32 data_02120eec;
extern u8 data_02120ef0[];
extern char data_02120ef5[];
extern s32 __GSIACResult;

#ifdef __cplusplus
}
#endif
#endif
